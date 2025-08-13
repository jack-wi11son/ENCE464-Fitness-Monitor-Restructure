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

//#include "button_manager.h"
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
commandStatus_t SendCommand(command_t* cmd) {
    if (commandQueue != NULL) {
        if (xQueueSend(commandQueue, cmd, 0) == pdPASS) {
            return CMD_SUCCESS;
        } else {
            return CMD_QUEUE_FULL; // Queue is full
        }
    }
    return CMD_QUEUE_ERROR; // Queue is not initialized
}


//*****************************************************************************
// ProcessCommand - Processes a command from the queue
// This function should be called by a task that continuously checks the queue
// Returns CMD_SUCCESS if the command was processed, CMD_QUEUE_EMPTY if no command is available,
// or CMD_QUEUE_ERROR if there was an error processing the command
//*****************************************************************************
static commandStatus_t ProcessCommand(const command_t* cmd) {
    if (commandQueue != NULL) {
        if (xQueueReceive(commandQueue, &cmd, portMAX_DELAY) == pdPASS) {
            // Dispatch command to appropriate module
            switch (cmd->type) {
                case CMD_NEXT_SCREEN:
                    // NextScreenDisplay();
                    break;
                case CMD_PREV_SCREEN:
                    // PrevScreenDisplay();
                    break;
                case CMD_SELECT_DISPLAY_MODE:
                    // SelectModeDisplay((displayMode_t)cmd->param);
                    break;
                case CMD_SELECT_UNITS:
                    // SelectUnitsDisplay((displayUnits_t)cmd->param);
                    break;
                case CMD_SET_STEP_GOAL:
                    // SetStepGoal(cmd->param);
                    break;
                case CMD_RESET_COUNTER:
                    // ResetDisplay();
                    // ResetStepCounter();
                    break;
                case CMD_NOTIFY_GOAL_COMPLETE:
                    // NotifyGoalComplete();//???????????
                    break;
                case CMD_ENTER_TEST_MODE:
                    // EnterTestModeStepCounter();
                    break;
                case CMD_EXIT_TEST_MODE:
                    // ExitTestModeStepCounter();
                    break;
                case CMD_SET_STEP_COUNT:
                    // Need to notify back that step count can't be set in normal mode!?
                    // SetStepCountStepCounter(cmd->param);
                    break;
                case CMD_SET_DISTANCE:
                    // Need to notify back that distance can't be set in normal mode!?
                    // SetDistanceStepCounter(cmd->param); 
                    break;
                // Add more cases as needed for other commands
                default:
                    // Handle unknown commands
                    break;
            }
            return CMD_SUCCESS; // Command processed successfully
        }
        return CMD_QUEUE_EMPTY; // Queue is empty, no command to process
    }
    return CMD_QUEUE_ERROR; // If queue is NULL or command processing fails
    
}

//*****************************************************************************
// CommandManagerTask - Task that processes commands from the queue
// This task should be created in the main function or initialization code
//*****************************************************************************
static void TaskCommand(void* params) {
    command_t cmd;
    while (1) {
        ProcessCommand(&cmd);
    }
}

void InitCommand(void) {
    commandQueue = xQueueCreate(COMMAND_QUEUE_LENGTH, sizeof(command_t));
    
    // MOVE THIS TO MAIN FUNCTION WHEN CREATING TASKS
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
#endif // UNIT_TEST