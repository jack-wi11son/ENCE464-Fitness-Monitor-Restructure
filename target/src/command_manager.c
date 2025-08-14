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
// Command Function pointers and mapping
//*****************************************************************************

typedef void (*commandFunc_t)(uint32_t param);

typedef struct {
    commandFunc_t func;
    uint32_t param;
} command_t;

static const commandFunc_t commandFunctions[NUM_CMD_TYPES] = {
    [CMD_NEXT_SCREEN] = NextScreenDisplay,
    // [CMD_PREV_SCREEN] = PrevScreenDisplay,
    // [CMD_SELECT_DISPLAY_MODE] = SelectModeDisplay,
    // [CMD_SELECT_UNITS] = SelectUnitsDisplay,
    // [CMD_SET_STEP_GOAL] = SetStepGoal,
    // [CMD_RESET_COUNTER] = ResetDisplay,
    // [CMD_NOTIFY_GOAL_COMPLETE] = NotifyGoalComplete,
    // [CMD_ENTER_TEST_MODE] = EnterTestModeStepCounter,
    // [CMD_EXIT_TEST_MODE] = ExitTestModeStepCounter,
    // [CMD_SET_STEP_COUNT] = SetStepCountStepCounter,
    // [CMD_SET_DISTANCE] = SetDistanceStepCounter
};

//*****************************************************************************
// SendCommand - Sends a command to the command queue, called by various sources
// Returns CMD_SUCCESS if the command was successfully sent, or an error code otherwise
//*****************************************************************************
commandStatus_t SendCommand(commandID_t cmdID, uint32_t param) {
    if (commandQueue != NULL) {
        if (cmdID < NUM_CMD_TYPES && commandFunctions[cmdID] != NULL) {
            command_t cmd;
            cmd.func = commandFunctions[cmdID];
            cmd.param = param;

            if (xQueueSend(commandQueue, &cmd, 0) == pdPASS) {
                return CMD_SUCCESS;
            } else {
                return CMD_QUEUE_FULL; // Queue is full
            }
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
            cmd->func(cmd->param); // Call the command function with the parameter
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
void TaskCommand(void* params) {
    command_t cmd;
    while (1) {
        ProcessCommand(&cmd);
        vTaskDelay(pdMS_TO_TICKS(10)); // Adjust delay as needed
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