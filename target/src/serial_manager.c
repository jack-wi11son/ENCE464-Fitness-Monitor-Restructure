// *******************************************************
// 
// uart_manager.c
//
// An interface for receiving and sending mainly serial
// commands over UART.
// 
//
// Jack Willson
// Last modified:  13-08-2025
// 
// *******************************************************

#include "serial_manager.h"
#include "serial_hal.h"
#include "command_manager.h"

//*****************************************************************************
// Constants
//*****************************************************************************


//*****************************************************************************
// Static variables
//*****************************************************************************
static char sendStr[MAX_SERIAL_STR_LEN];
static char receiveBuffer[MAX_SERIAL_STR_LEN];


//*****************************************************************************
// InitUartManager - Initializes the UART manager
//******************************************************************************
void InitSerial(void) {
    // Initialize the UART hardware abstraction layer
    InitSerialHal();
    
    
}

//*****************************************************************************
// EchoSerial - Receives a string over UART and echoes it back
//*****************************************************************************
void EchoSerial(void) {
    // Receive a string over UART
    ReceiveSerialHal(receiveBuffer, MAX_SERIAL_STR_LEN);
    
    // Echo the received string back over UART
    SendSerialHal(receiveBuffer);
}