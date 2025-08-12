// *******************************************************
// 
// command_manager.c
//
// An interface for managing commands from vaious sources.
//
// 
//
// Jack Willson
// Last modified:  12-08-2025
// 
// *******************************************************

#include "command_manager.h"
#include "FreeRTOS.h"
#include "queue.h"

#include "button_manager.h"
#include "display_manager.h"
#include "accl_manager.h"


//*****************************************************************************
// Constants
//*****************************************************************************
#define COMMAND_QUEUE_LENGTH 10


//*****************************************************************************
// Static variables
//*****************************************************************************
static QueueHandle_t commandQueue = NULL;


//*****************************************************************************
// SendCommand - Sends a command to the command queue, called by various sources
// Returns CMD_SUCCESS if the command was successfully sent, or an error code otherwise
//*****************************************************************************
CommandStatus_t SendCommand(Command_t* cmd) {
    if (commandQueue != NULL) {
        if (xQueueSend(commandQueue, cmd, 0) == pdPASS) {
            return CMD_SUCCESS;
        } else {
            return CMD_QUEUE_FULL; // Queue is full
        }
    }
    return CMD_QUEUE_ERROR; // Queue is not initialized
}

static void ProcessCommand(const Command_t* cmd) {
    if (xQueueReceive(commandQueue, &cmd, portMAX_DELAY) == pdPASS) {
        // Dispatch command to appropriate module
        switch (cmd->type) {
            case CMD_NEXT_SCREEN:
                //DisplayManager_NextScreen();
                break;
            case CMD_RESET_COUNTER:
                //AcclManager_ResetCounter();
                break;
            // Add other cases as needed
            default:
                // Handle unknown commands
                break;
        }
    }
    
}

//*****************************************************************************
// CommandManagerTask - Task that processes commands from the queue
// This task should be created in the main function or initialization code
//*****************************************************************************
static void TaskCommand(void* params) {
    Command_t cmd;
    while (1) {
        ProcessCommand(&cmd);
    }
}

void InitCommand(void) {
    commandQueue = xQueueCreate(COMMAND_QUEUE_LENGTH, sizeof(Command_t));
    xTaskCreate(TaskCommand, "Command_Task", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL);
}

//*****************************************************************************
// Unit Test Functions
//*****************************************************************************
#ifdef UNIT_TEST
QueueHandle_t GetCommandQueue(void) {
    return commandQueue;
}

void* GetTaskCommandFunction(void) {
    return (void*)TaskCommand;
}

void ResetCommandQueue(void) {
    commandQueue = NULL;
}

void* GetProcessCommandFunction(void) {
    return (void*)ProcessCommand;
}
#endif