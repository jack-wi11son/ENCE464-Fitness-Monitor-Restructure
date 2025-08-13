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
// static char sendStr[MAX_SERIAL_STR_LEN];
// static char receiveBuffer[MAX_SERIAL_STR_LEN];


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
    char receiveBuffer[MAX_SERIAL_STR_LEN] = {0};
    // Receive a string over UART
     if (ReceiveNonBlockingSerialHal(receiveBuffer, MAX_SERIAL_STR_LEN) > 0) {
        // Echo the received string back over UART
        SendBlockingSerialHal(receiveBuffer);
     }
    
}