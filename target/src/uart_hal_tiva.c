/*
 * serial_sender.c
 *
 * UART HAL for the TIVAWARE Tiva C series
 *
 *  Created on: 23/03/2022
 *      Author: Matt Suter
 *      Modified by: Jack Willson 13/8/2025
 *
 *  
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "inc/hw_memmap.h"
// #include "inc/hw_types.h"
// #include "inc/hw_ints.h"
#include "driverlib/gpio.h"
#include "driverlib/uart.h"
#include "driverlib/sysctl.h"
// #include "driverlib/systick.h"
// #include "driverlib/debug.h"
#include "driverlib/pin_map.h"
// #include "utils/ustdlib.h"
// #include "stdio.h"
// #include "stdlib.h"
#include "utils/ustdlib.h"


#include "serial_hal.h"


//********************************************************
// Constants and static vars
//********************************************************

//---USB Serial comms: UART0, Rx:PA0 , Tx:PA1
#define BAUD_RATE 9600
#define UART_USB_BASE           UART0_BASE
#define UART_USB_PERIPH_UART    SYSCTL_PERIPH_UART0
#define UART_USB_PERIPH_GPIO    SYSCTL_PERIPH_GPIOA
#define UART_USB_GPIO_BASE      GPIO_PORTA_BASE
#define UART_USB_GPIO_PIN_RX    GPIO_PIN_0
#define UART_USB_GPIO_PIN_TX    GPIO_PIN_1
#define UART_USB_GPIO_PINS      UART_USB_GPIO_PIN_RX | UART_USB_GPIO_PIN_TX



//*****************************************************************************
// Static variables
//*****************************************************************************
static char sendStr[MAX_SERIAL_STR_LEN + 1];


//*****************************************************************************
// InitSerialHal - Initialize the UART for serial communication
//*****************************************************************************
void InitSerialHal (void)
{
    //
    // Enable GPIO port A which is used for UART0 pins.
    //
    SysCtlPeripheralEnable(UART_USB_PERIPH_UART);
    SysCtlPeripheralEnable(UART_USB_PERIPH_GPIO);
    //
    // Select the alternate (UART) function for these pins.
    //
    GPIOPinTypeUART(UART_USB_GPIO_BASE, UART_USB_GPIO_PINS);
    GPIOPinConfigure (GPIO_PA0_U0RX);
    GPIOPinConfigure (GPIO_PA1_U0TX);

    // Set the UART clock source to the system clock.
    UARTConfigSetExpClk(UART_USB_BASE, SysCtlClockGet(), BAUD_RATE,
            UART_CONFIG_WLEN_8 | UART_CONFIG_STOP_ONE |
            UART_CONFIG_PAR_NONE);
    UARTFIFOEnable(UART_USB_BASE);
    UARTEnable(UART_USB_BASE);
}


//*****************************************************************************
// SendSerialHal - Send a string over serial
//*****************************************************************************
void SendSerialHal (char *pucBuffer)
{
    // Loop while there are more characters to send.
    while(*pucBuffer)
    {
        // Write the next character to the UART Tx FIFO.
        UARTCharPut(UART_USB_BASE, *pucBuffer);
        pucBuffer++;
    }
}

//*****************************************************************************
// ReceiveSerialHal - Receive a string over serial
//*****************************************************************************
uint32_t ReceiveSerialHal(char *pucBuffer, uint32_t bufferSize)
{
    uint32_t index = 0;

    // Loop until the buffer is full or a newline/carriage return is received
    while (index < (bufferSize - 1))
    {
        // Wait for a character to be available
        while (!UARTCharsAvail(UART_USB_BASE));

        // Read the character from the UART
        char c = UARTCharGet(UART_USB_BASE);

        // Check for newline or carriage return
        if (c == '\n' || c == '\r')
        {
            break;
        }

        // Store the character in the buffer
        pucBuffer[index++] = c;
    }

    // Null-terminate the string
    pucBuffer[index] = '\0';

    // Return the number of characters received
    return index;
}


//*****************************************************************************
// PlotSerialHal - Send four values over serial for plotting
//*****************************************************************************
void PlotSerialHal(int16_t value1, int16_t value2, int16_t value3, int16_t value4)
{
    usprintf(sendStr, "%d, %d, %d, %d\r\n", value1, value2, value3, value4);
    SendSerialHal(sendStr);
}

