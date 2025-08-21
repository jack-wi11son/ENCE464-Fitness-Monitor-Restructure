// *******************************************************
// 
// serial_manager.c
//
// An interface for receiving and sending mainly serial
// commands over UART.
// 
//
// Jack Willson, Mae Cradock 
// Last modified:  20/08/25
// 
// *******************************************************

//#define DEBUG

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "utils/ustdlib.h"

#include "FreeRTOS.h"
#include "task.h"

#include "serial_manager.h"
#include "serial_hal.h"
#include "command_manager.h"
#include "semphr.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define EMPTY_STR 1 // Empty string has length 1 (null terminator, \0)
#define MS_PER_SECOND 1000
#define RATE_SERIAL_UPDATE_HZ 200 // Needs to be high otherwise partial strings can be received

//*****************************************************************************
// Static variables
//*****************************************************************************
static SemaphoreHandle_t serialMutex;

//*****************************************************************************
// Assertions (compile-time checks)
//*****************************************************************************
_Static_assert(MS_PER_SECOND == 1000, "MS_PER_SECOND should be 1000");
_Static_assert(RATE_SERIAL_UPDATE_HZ > 0, "RATE_SERIAL_UPDATE_HZ must be positive");

_Static_assert(MAX_SERIAL_STR_LEN > EMPTY_STR, "MAX_SERIAL_STR_LEN must be larger than EMPTY_STR");
_Static_assert(MAX_SERIAL_STR_LEN > 10, "MAX_SERIAL_STR_LEN is suspiciously small; must hold commands plus parameters");



//*****************************************************************************
// EchoSerial - Receives a string over serial and echoes it back
//*****************************************************************************
void EchoSerial(void) 
{
    char receiveBuffer[MAX_SERIAL_STR_LEN] = {0};
    // Receive a string over serial

    // Take the displayMutex for the entire function of display update for a consistant state 
    xSemaphoreTake(serialMutex, portMAX_DELAY);

     if (ReceiveNonBlockingSerialHal(receiveBuffer, MAX_SERIAL_STR_LEN) > 0) {
        // Echo the received string back over serial
        SendBlockingSerialHal(receiveBuffer);
     }

    //Give the displayMutex back to allow other tasks to use it 
    xSemaphoreGive(serialMutex);
    
}

//*****************************************************************************
// SendSerial - Sends a string over serial
//*****************************************************************************
void SendSerial(const char* buffer)
{
    // Take the serialMutex for the entire function of sending a string
    xSemaphoreTake(serialMutex, portMAX_DELAY);

    // Send the string over serial
    SendBlockingSerialHal(buffer);

    // Give the serialMutex back to allow other tasks to use it 
    xSemaphoreGive(serialMutex);
}

//*****************************************************************************
// CommandSerial - Processes serial commands
// This function should be called by a task that continuously checks for serial commands
//*****************************************************************************
void CommandSerial(void)
{
    char receiveBuffer[MAX_SERIAL_STR_LEN] = {0};
    if (ReceiveNonBlockingSerialHal(receiveBuffer, MAX_SERIAL_STR_LEN) > EMPTY_STR)
    {
        #ifdef DEBUG
        SendBlockingSerialHal("Echo:");
        SendBlockingSerialHal(receiveBuffer);
        SendBlockingSerialHal("\r\n");
        #endif // DEBUG

        // Check prefix
        if (ustrncmp(receiveBuffer, "fm!", 3) != 0)
        {
            SendBlockingSerialHal("{\"status\":\"error\",\"msg\":\"Command Prefix Error\"}\r\n");
            return;
        }

        // Find command and optional parameter
        char *cmdStr = receiveBuffer + 3; // skip "fm!"
        char *paramStr = ustrstr(cmdStr, "!");

        uint32_t param = UINT32_MAX;   // default if no param given
        bool hasParam = false;

        // Clip cmdStr at '!' if it exists, and set paramStr to the rest
        if (paramStr != NULL)
        {
            *paramStr = '\0';   // terminate command string
            paramStr++;         // move to param

            param = (uint32_t)atoi(paramStr);
            hasParam = true;
        }

        // Build command struct
        command_t cmd;

        #ifdef DEBUG
        // Debug prints
        SendBlockingSerialHal("cmd:[");
        SendBlockingSerialHal(cmdStr);
        SendBlockingSerialHal("]\r\n");
        #endif // DEBUG

        // Map string to commandID_t, if it fails, send error
        if (StringToIDCommand(cmdStr, &cmd) == false) {
            SendBlockingSerialHal("{\"status\":\"error\",\"msg\":\"Unknown command\"}\r\n");
            return;
        }

        if (hasParam) {
            // If nothing after the '!', fail the command
            if (*paramStr == '\0') {
                SendBlockingSerialHal("{\"status\":\"error\",\"msg\":\"Parameter missing\"}\r\n");
                return;
            }
        }


        #ifdef DEBUG
        // Debug prints
        char paramNum[20];
        if (hasParam) {
            SendBlockingSerialHal("paramStr:[");
            SendBlockingSerialHal(paramStr);
            SendBlockingSerialHal("]\r\n");
            usprintf(paramNum, "paramNum:[%u]\r\n", param);
            SendBlockingSerialHal(paramNum);
        } else {
            SendBlockingSerialHal("no param\r\n");
        }
        #endif // DEBUG

        
        cmd.param = param;  // still set something, even if unused


        #ifdef DEBUG
        // Valid cmd created
        SendBlockingSerialHal("Successish\r\n");
        #endif // DEBUG

        // Send command to manager
        commandStatus_t status = SendCommand(cmd);

        // Format JSON response
        char response[MAX_SERIAL_STR_LEN];
        if (status == CMD_SUCCESS) {
            if (cmd.ID == get) {
                return; // Don't send a response here, as it's handled in the SendGetResponse function
            }

            usprintf(response, "{\"status\":\"ok\"}\r\n");

        } else if (status == CMD_PARAM_ERROR) {
            usprintf(response, "{\"status\":\"error\",\"msg\":\"Param Required\"}\r\n");
        } else {
            usprintf(response, "{\"status\":\"error\",\"msg\":\"Queue Error\"}\r\n");
        }

        SendBlockingSerialHal(response);

    }
}

//*****************************************************************************
// TaskSerial - Main task for processing serial commands
// 
//*****************************************************************************
void TaskSerial(void* args)
{
    vTaskDelay(pdMS_TO_TICKS(100));
    TickType_t lastWakeTime = xTaskGetTickCount();
    while (1) {
        xSemaphoreTake(serialMutex, portMAX_DELAY);
        CommandSerial();
        xSemaphoreGive(serialMutex);
        
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_SERIAL_UPDATE_HZ));

        #ifdef UNIT_TEST
        break;
        #endif // UNIT_TEST
    }

}


//*****************************************************************************
// InitSerial - Initializes the serial manager
//******************************************************************************
void InitSerial(void) 
{
    // Initialize the serial hardware abstraction layer
    InitSerialHal();
    serialMutex = xSemaphoreCreateMutex();
}