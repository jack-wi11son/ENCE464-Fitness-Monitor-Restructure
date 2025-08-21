// *******************************************************
// 
// error_blink_hal_tive.c
//
// Jack Willson
// Last modified:  20/08/25
// 
// *******************************************************

#include "error_blink_hal.h"
#include <stdint.h>
#include <stdbool.h>
#include "driverlib/sysctl.h"
#include "driverlib/gpio.h"
#include "inc/hw_memmap.h"

// ======= CONFIGURE YOUR LED HERE =======
#define ERROR_LED_PERIPH   SYSCTL_PERIPH_GPIOF
#define ERROR_LED_PORT     GPIO_PORTF_BASE
#define ERROR_LED_PIN      GPIO_PIN_1   // On TivaC Launchpad: PF1 = Red LED
// =======================================

// crude busy-wait delay in milliseconds using SysCtlDelay
static void BusyDelayMs(uint32_t ms)
{
    uint32_t sysclk = SysCtlClockGet(); // system clock in Hz
    uint32_t delay_count = (sysclk / 1000 / 3) * ms; // SysCtlDelay counts in 3 cycles
    SysCtlDelay(delay_count);
}

void ErrorBlinkInit(void)
{
    SysCtlPeripheralEnable(ERROR_LED_PERIPH);
    while(!SysCtlPeripheralReady(ERROR_LED_PERIPH)) { }

    GPIOPinTypeGPIOOutput(ERROR_LED_PORT, ERROR_LED_PIN);
    GPIOPinWrite(ERROR_LED_PORT, ERROR_LED_PIN, 0); // start off
}

void ErrorBlinkForever(void)
{
    ErrorBlinkInit();

    const uint32_t blink_ms = 500; // 500 ms blink period

    while(1) {
        // Toggle LED
        uint8_t state = GPIOPinRead(ERROR_LED_PORT, ERROR_LED_PIN);
        GPIOPinWrite(ERROR_LED_PORT, ERROR_LED_PIN, state ? 0 : ERROR_LED_PIN);

        // Delay for blink_ms
        BusyDelayMs(blink_ms);
    }
}
