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

#include <stdint.h>
#include <stdlib.h>
#include "utils/ustdlib.h"

#include "FreeRTOS.h"
#include "task.h"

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

//*****************************************************************************
// CommandSerial - Processes serial commands
// This function should be called by a task that continuously checks for serial commands
//*****************************************************************************
void TaskSerial(void* params)
{
    while (1) {
        char receiveBuffer[MAX_SERIAL_STR_LEN] = {0};
        if (ReceiveNonBlockingSerialHal(receiveBuffer, MAX_SERIAL_STR_LEN) > 3)
        {
            // Check prefix
            if (ustrncmp(receiveBuffer, "fm!", 3) != 0)
            {
                SendBlockingSerialHal("{\"status\":\"error\",\"msg\":\"Missing prefix\"}\r\n");
                return;
            }

            // Find command and optional parameter
            char *cmdStr = receiveBuffer + 3;
            char *split = "!";
            char *paramStr = ustrstr(cmdStr, split);

            uint32_t param;

            if (paramStr)
            {
                *paramStr = '\0'; // Split command and param
                paramStr++;
                param = (uint32_t)atoi(paramStr);

            } else {
                SendBlockingSerialHal("{\"status\":\"error\",\"msg\":\"Command Error\"}\r\n");
                return;
            }

            command_t cmd;
            cmd.param = param;

            // Map string to commandType_t
            if (ustrcmp(cmdStr, "CMD_NEXT_SCREEN") == 0)
                cmd.ID = CMD_NEXT_SCREEN;
            // else if (strcmp(cmdStr, "CMD_PREV_SCREEN") == 0)
            //     cmd.ID = CMD_PREV_SCREEN;
            // else if (strcmp(cmdStr, "CMD_SELECT_DISPLAY_MODE") == 0)
            //     cmd.ID = CMD_SELECT_DISPLAY_MODE;
            // else if (strcmp(cmdStr, "CMD_SELECT_UNITS") == 0)
            //     cmd.ID = CMD_SELECT_UNITS;
            // else if (strcmp(cmdStr, "CMD_SET_STEP_GOAL") == 0)
            //     cmd.ID = CMD_SET_STEP_GOAL;
            // else if (strcmp(cmdStr, "CMD_RESET_COUNTER") == 0)
            //     cmd.ID = CMD_RESET_COUNTER;
            // else if (strcmp(cmdStr, "CMD_NOTIFY_GOAL_COMPLETE") == 0)
            //     cmd.ID = CMD_NOTIFY_GOAL_COMPLETE;
            // else if (strcmp(cmdStr, "CMD_ENTER_TEST_MODE") == 0)
            //     cmd.ID = CMD_ENTER_TEST_MODE;
            // else if (strcmp(cmdStr, "CMD_EXIT_TEST_MODE") == 0)
            //     cmd.ID = CMD_EXIT_TEST_MODE;
            // else if (strcmp(cmdStr, "CMD_SET_STEP_COUNT") == 0)
            //     cmd.ID = CMD_SET_STEP_COUNT;
            // else if (strcmp(cmdStr, "CMD_SET_DISTANCE") == 0)
            //     cmd.ID = CMD_SET_DISTANCE;
            else
            {
                SendBlockingSerialHal("{\"status\":\"error\",\"msg\":\"Unknown command\"}\r\n");
                return;
            }

            // Send command to manager
            commandStatus_t status = SendCommand(cmd);

            // Format JSON response
            char response[MAX_SERIAL_STR_LEN];
            if (status == CMD_SUCCESS)
                usprintf(response, "{\"status\":\"ok\"}\r\n");
            else
                usprintf(response, "{\"status\":\"error\",\"msg\":\"cmd failed\"}\r\n");

            SendBlockingSerialHal(response);
        }
        vTaskDelay(pdMS_TO_TICKS(50)); // Adjust delay as needed
    }

}


//*****************************************************************************
// InitUartManager - Initializes the UART manager
//******************************************************************************
void InitSerial(void) {
    // Initialize the UART hardware abstraction layer
    InitSerialHal();
    
    // MOVE THIS TO MAIN FUNCTION WHEN CREATING TASKS
    xTaskCreate(TaskSerial, "Serial_Task", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL);
}