/*!
  @file messaging.c

  @brief Driver program to demo inter-task messaging, receiving USB messages,
         and queue encapsulation

*/

#include <stdint.h>

// Hardware platform libraries
#include <driverlib/gpio.h>
#include <driverlib/interrupt.h>
#include <driverlib/pin_map.h>
#include <driverlib/sysctl.h>
#include <driverlib/uart.h>
#include <inc/hw_memmap.h>
#include <inc/hw_types.h>
#include <time.h>
#include <utils/ustdlib.h>

// FreeRTOS libraries
#include <FreeRTOS.h>
#include <task.h>

// App-specific libraries
#include "assert.h"
#include "bounce.h"
#include "message.h"
#include "oled_task.h"
#include "ping.h"
#include "uart_echo.h"

#define LED_PERIPH SYSCTL_PERIPH_GPIOF
#define LED_PORT GPIO_PORTF_BASE
#define LED_R GPIO_PIN_1
#define LED_G GPIO_PIN_3
#define LED_B GPIO_PIN_2
#define LED_RGB (LED_R | LED_G | LED_B)

// ---------------------------------------------------------------------------
// Use the red LED to indicate a failed assertion
static void Led_init() {
    SysCtlPeripheralEnable(LED_PERIPH);
    GPIOPinTypeGPIOOutput(LED_PORT, LED_RGB);
}

inline static void Led_toggle() {
    GPIOPinWrite(GPIO_PORTF_BASE, LED_RGB,
                 GPIOPinRead(GPIO_PORTF_BASE, LED_R) ^ LED_R);
}

// This is an error handling function called when FreeRTOS asserts.
// Should be used for debugging purposes
void vAssertCalled([[maybe_unused]] const char* pcFile,
                   [[maybe_unused]] unsigned long ulLine) {
    while (1) {
        Led_toggle();
        SysCtlDelay(SysCtlClockGet() / 24);
    }
}

// ---------------------------------------------------------------------------
// App setup and scheduler kickoff

UartEchoTaskConfig echo_config = {.oled_line = 1};
PingTaskConfig ping_config = {.oled_line = 0, .reflectors = nullptr};
BounceTaskConfig bounce_config = {.input = nullptr};

QueueHandle_t bounce_queue;

int main(void) {
    SysCtlClockSet(SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN |
                   SYSCTL_XTAL_16MHZ);

    IntMasterDisable();
    
    // Hardware setup
    Led_init();
    UartEcho_init();
    PingTask_init();
    BounceTask_init();

    // Task setup
    bounce_queue = xQueueCreate(3, sizeof(Message));
    ping_config.reflectors = bounce_queue;
    bounce_config.input = bounce_queue;

    OledTask_create(4); // An encapsulated task/queue
    xTaskCreate(UartEchoTask, "echo", 256, &echo_config, 3, NULL);
    xTaskCreate(PingTask, "ping", 256, &ping_config, 2, NULL);
    xTaskCreate(BounceTask, "bounceA", 128, &bounce_config, 1, NULL);
    xTaskCreate(BounceTask, "bounceB", 128, &bounce_config, 1, NULL);
    xTaskCreate(BounceTask, "bounceC", 128, &bounce_config, 1, NULL);

    IntMasterEnable();
    vTaskStartScheduler();

    // Should never get here since the RTOS should never "exit".
    ASSERT(false);
}
