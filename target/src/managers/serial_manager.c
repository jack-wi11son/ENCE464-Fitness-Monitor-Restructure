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

#define DEBUG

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

//*****************************************************************************
// Static variables
//*****************************************************************************
// static char sendStr[MAX_SERIAL_STR_LEN];
// static char receiveBuffer[MAX_SERIAL_STR_LEN];
static SemaphoreHandle_t serialMutex;


//*****************************************************************************
// EchoSerial - Receives a string over UART and echoes it back
//*****************************************************************************
void EchoSerial(void) {
    char receiveBuffer[MAX_SERIAL_STR_LEN] = {0};
    // Receive a string over UART

    // Take the displayMutex for the entire function of display update for a consistant state 
    xSemaphoreTake(serialMutex, portMAX_DELAY);

     if (ReceiveNonBlockingSerialHal(receiveBuffer, MAX_SERIAL_STR_LEN) > 0) {
        // Echo the received string back over UART
        SendBlockingSerialHal(receiveBuffer);
     }

    //Give the displayMutex back to allow other tasks to use it 
    xSemaphoreGive(serialMutex);
    
}

//*****************************************************************************
// CommandSerial - Processes serial commands
// This function should be called by a task that continuously checks for serial commands
//*****************************************************************************
void TaskSerial(void* params)
{
    vTaskDelay(pdMS_TO_TICKS(100));
    while (1) {
        char receiveBuffer[MAX_SERIAL_STR_LEN] = {0};

        xSemaphoreTake(serialMutex, portMAX_DELAY);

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
                continue;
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

                // If nothing after the '!', fail the command
                if (*paramStr == '\0') {
                    SendBlockingSerialHal("{\"status\":\"error\",\"msg\":\"Parameter missing\"}\r\n");
                    continue;
                }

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
                continue;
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
                    continue; // Don't send a response here, as it's handled in the SendGetResponse function
                }

                usprintf(response, "{\"status\":\"ok\"}\r\n");

            } else if (status == CMD_PARAM_ERROR) {
                usprintf(response, "{\"status\":\"error\",\"msg\":\"Param Required\"}\r\n");
            } else {
                usprintf(response, "{\"status\":\"error\",\"msg\":\"Queue Error\"}\r\n");
            }

            SendBlockingSerialHal(response);

        }

        xSemaphoreGive(serialMutex);

        vTaskDelay(pdMS_TO_TICKS(5)); // Adjust delay as needed
    }

}

void SendSerial(const char* buffer)
{
    // Take the serialMutex for the entire function of sending a string
    xSemaphoreTake(serialMutex, portMAX_DELAY);

    // Send the string over UART
    SendBlockingSerialHal(buffer);

    // Give the serialMutex back to allow other tasks to use it 
    xSemaphoreGive(serialMutex);
}




//*****************************************************************************
// InitUartManager - Initializes the UART manager
//******************************************************************************
void InitSerial(void) {
    // Initialize the UART hardware abstraction layer
    InitSerialHal();
    serialMutex = xSemaphoreCreateMutex();
    // MOVE THIS TO MAIN FUNCTION WHEN CREATING TASKS
    xTaskCreate(TaskSerial, "Serial_Task", 512, NULL, tskIDLE_PRIORITY + 1, NULL);
}