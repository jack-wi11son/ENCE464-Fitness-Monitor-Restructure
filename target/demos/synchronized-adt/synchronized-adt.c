/*!
  @file synchronized-adt.c

  @brief Driver program to demo the Balance synchronized ADT.

  The current balance is printed to the OLED, along with a ":)".
  If the balance is ever "overdrawn" (more removed than was added) then
  the ":)" will become a ":(". Provided the synchronization is working
  correctly the balance should never become overdrawn.

*/

#include <stdint.h>

// Hardware platform libraries
#include "OrbitOLED/OrbitOLEDInterface.h"
#include <driverlib/sysctl.h>
#include <utils/ustdlib.h>

// FreeRTOS libraries
#include <FreeRTOS.h>
#include <task.h>

// App-specific libraries
#include "assert.h"
#include "balance/balance.h"

#define OLED_MSG_SIZE 32

// Gather settings for the update tasks into somerhing that can be
// passed to each task
typedef struct {
    Balance* balance;
    const uint8_t amount;
    const uint16_t add_delay_ticks;
    const uint16_t remove_delay_ticks;
    const uint32_t loop_limit;
} UpdateTaskParams;

// ---------------------------------------------------------------------------
// Tasks that use the shared synchronized ADT

// The tasks below are emphatically NOT well-designed. There are
// magic numbers, repetitive code and other sloppy practices. My goal was
// to keep the tasks fairly simple and straightforward to understand.

// Avoid invoking the scheduler if the delay is 0
static inline void delay(uint16_t ticks) {
    if (ticks > 0) {
        vTaskDelay(ticks);
    }
}

// Periodically update the balance, adding and then removing the same amount.
void updateTask(void* params) {
    // Using vTaskDelay (through the delay() inline function) ensures a
    // stable interval between additions and removals rather than a stable
    // execution period, which creates a little more timing variability
    // and thus a greater chance of a race condition.

    // Setup
    UpdateTaskParams* task_params = (UpdateTaskParams*)params;

    // Loop
    for (;;) {
        for (uint32_t i = 0; i < task_params->loop_limit; i++) {
            Balance_add(task_params->balance, task_params->amount);
        }
        delay(task_params->add_delay_ticks);

        for (uint32_t i = 0; i < task_params->loop_limit; i++) {
            Balance_remove(task_params->balance, task_params->amount);
        }
        delay(task_params->remove_delay_ticks);
    }
}

// Periodically report the balance
void balanceTask(void* params) {
    // Setup
    char msg[OLED_MSG_SIZE];
    TickType_t wake_time = xTaskGetTickCount();
    Balance* balance = (Balance*)params; // Recover the Balance*

    OLEDInitialise();

    // Loop
    for (;;) {
        OLEDClear();

        usnprintf(msg, sizeof(msg), "%u", Balance_getAmount(balance));
        OLEDStringDraw(msg, 0, 0);

        usnprintf(msg, sizeof(msg), " :%c",
                  Balance_isOverdrawn(balance) ? '(' : ')');
        OLEDStringDraw(msg, 0, 1);

        vTaskDelayUntil(&wake_time, pdMS_TO_TICKS(100));
    }
}

// ---------------------------------------------------------------------------
// App setup and scheduler kickoff

Balance* balance;

// The updateA task has delays of 0, which means that it essentially
// runs continuously unless preempted.
UpdateTaskParams updateA = {.balance = nullptr,
                            .amount = 1,
                            .add_delay_ticks = 0,
                            .remove_delay_ticks = 0,
                            .loop_limit = 100};
UpdateTaskParams updateB = {.balance = nullptr,
                            .amount = 2,
                            .add_delay_ticks = 3,
                            .remove_delay_ticks = 5,
                            .loop_limit = 1000};
UpdateTaskParams updateC = {.balance = nullptr,
                            .amount = 4,
                            .add_delay_ticks = 17,
                            .remove_delay_ticks = 23,
                            .loop_limit = 1000};

int main(void) {
    SysCtlClockSet(SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN |
                   SYSCTL_XTAL_16MHZ);

    balance = Balance_new();
    updateA.balance = balance;
    updateB.balance = balance;
    updateC.balance = balance;

    // The default FreeRTOSConfig.h we're using has time-slicing
    // turned off. So I've given the tasks different priorities to
    // ensure that preemption will cause context switches at something
    // other than a blocking system call.
    xTaskCreate(&balanceTask, "balance", 256, balance, 4, NULL);
    xTaskCreate(&updateTask, "updateA", 128, &updateA, 1, NULL);
    xTaskCreate(&updateTask, "updateB", 128, &updateB, 2, NULL);
    xTaskCreate(&updateTask, "updateC", 128, &updateC, 3, NULL);

    vTaskStartScheduler();

    // Should never get here since the RTOS should never "exit".
    ASSERT(false);
}

// This is an error handling function called when FreeRTOS asserts.
// Should be used for debugging purposes
void vAssertCalled([[maybe_unused]] const char* pcFile,
                   [[maybe_unused]] unsigned long ulLine) {
    while (1) {
        continue;
    }
}
