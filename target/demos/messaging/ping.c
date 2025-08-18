/*!
  @file ping.c

  @brief Periodically "ping" another task

*/

#include <stdint.h>
#include <stdbool.h>

// Hardware platform libraries
#include <driverlib/gpio.h>
#include <driverlib/interrupt.h>
#include <driverlib/pin_map.h>
#include <driverlib/sysctl.h>
#include <inc/hw_ints.h>
#include <inc/hw_memmap.h>
#include <utils/ustdlib.h>

// FreeRTOS libraries
#include <FreeRTOS.h>
#include <queue.h>
#include <task.h>
#include <timers.h>

// App-specific libraries
#include "assert.h"
#include "message.h"
#include "oled_task.h"
#include "ping.h"

//-----------------------------------------------------------------------------
// Configuration and internal state

static const int INPUT_QUEUE_SIZE = 5;
static QueueHandle_t input;
static TimerHandle_t ping_timer;
static TimerHandle_t button_timer;

static const int PING_INTERVAL_MSEC = 1000;
static const int BUTTON_INTERVAL_MSEC = 10;
static const int BUTTON_POLL_COUNT_AS_STABLE = 5;

#define BUTTON_SYSCTL_P SYSCTL_PERIPH_GPIOE
#define BUTTON_PORT_BASE GPIO_PORTE_BASE
#define BUTTON_INT_PIN GPIO_INT_PIN_0
#define BUTTON_PIN GPIO_PIN_0
#define BUTTON_INT INT_GPIOE
#define BUTTON_NAME BTN_UP

typedef enum { IDLE, PINGING } TaskState;

static PingTaskConfig* config;
static uint32_t ping_sequence_number = 0;

//-----------------------------------------------------------------------------
// Internal prototypes

static inline TaskState ping_state_idle_enter(void);
static inline void ping_state_idle_exit(void);
static TaskState ping_state_idle(const Message* msg);
static inline TaskState ping_state_pinging_enter(void);
static inline void ping_state_pinging_exit(void);
static TaskState ping_state_pinging(const Message* msg);
static void timer_tick(TimerHandle_t);
static void timer_button_poll(TimerHandle_t);
static void gpio_setup(void);
static void gpio_interrupt_enable(void);
static void gpio_isr(void);

//-----------------------------------------------------------------------------
// Public interface

void PingTask_init() {

    gpio_setup();

    // The button polling timer is started by a GPIO ISR
    button_timer =
        xTimerCreate("ButtonTimer", pdMS_TO_TICKS(BUTTON_INTERVAL_MSEC), pdTRUE,
                     NULL, timer_button_poll);
    ASSERT(button_timer != NULL);

    // The 1 second repeating timer is activated in the PINGING state
    ping_timer = xTimerCreate("PingTimer", pdMS_TO_TICKS(PING_INTERVAL_MSEC),
                              pdTRUE, NULL, timer_tick);
    ASSERT(ping_timer != NULL);

    input = xQueueCreate(INPUT_QUEUE_SIZE, sizeof(Message));
    ASSERT(input != NULL);
}

// The task is structured as an event-driven state machine that blocks waiting
// on input messages. How the messages are handled depends on the current state
// of the task.
void PingTask(void* arg) {
    Message msg;
    TaskState task_state;

    ASSERT(arg != NULL);

    config = (PingTaskConfig*)arg;
    ASSERT(config->reflectors != NULL);

    // Initial state
    task_state = ping_state_idle_enter();

    for (;;) {
        if (xQueueReceive(input, &msg, portMAX_DELAY) == pdTRUE) {
            // Instead of a symbolic state you could store the current
            // "state" as a function pointer that gets updated
            // when a state transition occurs.
            switch (task_state) {
            case IDLE:
                task_state = ping_state_idle(&msg);
                break;
            case PINGING:
                task_state = ping_state_pinging(&msg);
                break;
            default:
                ASSERT(false);
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Internal implementation

// In the IDLE state the task just waits for button presses
static inline TaskState ping_state_idle_enter() {
    OledTask_print("Idle", 0, config->oled_line);
    return IDLE;
}

static inline void ping_state_idle_exit() {
    OledTask_clear_line(config->oled_line);
}

static TaskState ping_state_idle(const Message* msg) {
    TaskState next_state = IDLE;

    switch (msg->event) {
    case EV_BUTTON_PRESS:
        ping_state_idle_exit();
        next_state = ping_state_pinging_enter();
        break;

    case EV_BUTTON_RELEASE: // Ignore this event in the IDLE state
        break;
    case EV_TIMER_TICK: // Ignore this event in the IDLE state
        break;
    case EV_BOUNCE: // Ignore this event in the IDLE state
        break;

    default: // Should never receive any other kind of message
        ASSERT(false);
    }
    return next_state;
}

// In the PINGING state the task periodically generates a "ping"
// message. When a "bounce" is received in response to a "ping"
// the response is printed to the display
static inline TaskState ping_state_pinging_enter() {
    xTimerStart(ping_timer, 0);
    OledTask_print("Pinging", 0, config->oled_line);
    return PINGING;
}

static inline void ping_state_pinging_exit() {
    xTimerStop(ping_timer, 0);
    OledTask_clear_line(config->oled_line);
}

static TaskState ping_state_pinging(const Message* msg) {
    TaskState next_state = PINGING;
    char out[32];

    switch (msg->event) {
    case EV_TIMER_TICK:
        const Message ping = {.event = EV_PING,
                              .ping = {
                                  .sequence_number = ping_sequence_number++,
                                  .send_tick = xTaskGetTickCount(),
                                  .response_queue = input,
                              }};
        xQueueSend(config->reflectors, &ping, 0);
        break;

    case EV_BUTTON_PRESS:
        ping_state_pinging_exit();
        next_state = ping_state_idle_enter();
        break;

    case EV_BOUNCE:
        usnprintf(out, sizeof(out), "%s: %u (%u)", msg->bounce.task_name,
                  msg->bounce.sequence_number, msg->bounce.tick_delta);
        OledTask_clear_line(config->oled_line);
        OledTask_print(out, 0, config->oled_line);
        break;

    case EV_BUTTON_RELEASE: // Ignore this event
        break;

    default: // Should never receive any other kind of message
        ASSERT(false);
    }
    return next_state;
}

// Callback used by the PINGING timer. Generates a "timer tick" event
// each time the timer fires
static void timer_tick(TimerHandle_t timer) {
    (void)timer;
    const Message msg = {.event = EV_TIMER_TICK};
    xQueueSend(input, &msg, 0);
}

// Callback used by the button timer. Polls the button until
// the level is stable (defined as being the same value for
// BUTTON_POLL_COUNT_AS_STABLE consecutive polled values).
static void timer_button_poll(TimerHandle_t timer) {

    // Internal polling state
    static bool button_state = false;
    static bool button_last_val = false;
    static uint32_t consecutive_matches = 0;

    // Current button value
    uint8_t gpio_state = GPIOPinRead(BUTTON_PORT_BASE, BUTTON_INT_PIN);
    bool button_val = (gpio_state == BUTTON_INT_PIN);

    if (button_val != button_last_val) {
        consecutive_matches = 0;
    } else {
        consecutive_matches++;
        if (consecutive_matches >= BUTTON_POLL_COUNT_AS_STABLE) {
            // Stable state - stop polling and restart the ISR
            xTimerStop(timer, 0);
            GPIOIntEnable(BUTTON_PORT_BASE, BUTTON_INT_PIN);

            // Signal transition event if one has occurred
            if (button_val != button_state) {
                const Message msg = {
                    .event = (button_val ? EV_BUTTON_PRESS : EV_BUTTON_RELEASE),
                    .button = BUTTON_NAME};
                xQueueSend(input, &msg, 0);
            }

            // Reset
            button_state = button_val;
            consecutive_matches = 0;
        }
    }

    button_last_val = button_val;
}

// Setup PC4 as input with pull-down and rising/falling edge interrupts
static void gpio_setup() {
    SysCtlPeripheralEnable(BUTTON_SYSCTL_P);
    while (!SysCtlPeripheralReady(BUTTON_SYSCTL_P)) {
        continue;
    }

    GPIOPinTypeGPIOInput(BUTTON_PORT_BASE, BUTTON_PIN);
    GPIOPadConfigSet(BUTTON_PORT_BASE, BUTTON_PIN, GPIO_STRENGTH_2MA,
                     GPIO_PIN_TYPE_STD_WPD);

    GPIOIntTypeSet(BUTTON_PORT_BASE, BUTTON_PIN, GPIO_BOTH_EDGES);
    GPIOIntRegister(BUTTON_PORT_BASE, gpio_isr);

    // IMPORTANT: must set the interrupt to be greater than or equal to
    // configMAX_SYSCALL_INTERRUPT_PRIORITY, otherwise will cause an assertion
    // failure
    // See
    // https://www.freertos.org/Documentation/02-Kernel/03-Supported-devices/04-Demos/ARM-Cortex/RTOS-Cortex-M3-M4
    IntPrioritySet(BUTTON_INT, pdTM4C_RTOS_INTERRUPT_PRIORITY(1));

    GPIOIntEnable(BUTTON_PORT_BASE, BUTTON_INT_PIN);
    IntEnable(BUTTON_INT);
}

// A rising or falling edge will generate an interrupt.
// The ionterrupt starts a button timer, which polls until
// the button logic level has become stable.
static void gpio_isr() {
    BaseType_t higher_pri_woken = pdFALSE;

    // Prevent the interrupt from immediately retriggering on ISR exit
    GPIOIntClear(BUTTON_PORT_BASE, BUTTON_INT_PIN);

    // Disable the interrupt until bounce has settled.
    GPIOIntDisable(BUTTON_PORT_BASE, BUTTON_INT_PIN);

    // Kick of button polling
    xTimerStartFromISR(button_timer, &higher_pri_woken);
    portYIELD_FROM_ISR(higher_pri_woken);
}