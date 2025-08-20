// *******************************************************
// 
// command_manager.c
//
// An interface for managing commands from vaious sources.
//
// 
//
// Jack Willson
// Last modified:  12/08/2025
// 
// *******************************************************

#include "command_manager.h"
#include "utils/ustdlib.h"
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

#include "display_manager.h"
#include "accl_manager.h"
#include "goal_manager.h"
#include "get_response.h"


//*****************************************************************************
// Constants
//*****************************************************************************
#define COMMAND_QUEUE_LENGTH 5
#define MAX_COMMAND_STR_LEN 64


//*****************************************************************************
// Static variables
//*****************************************************************************
static QueueHandle_t commandQueue = NULL;
static commandStatus_t status; //Unused 

//*****************************************************************************
// Function prototypes
//*****************************************************************************
extern void vAssertCalled(const char * pcFile, unsigned long ulLine);
static void ResetDeviceHelper(uint32_t param); // Helper function to reset the device state


// THESE COULD GO TO A COMMAND CONFIG.H FILE
// Command Function pointer
typedef void (*commandFunc_t)(uint32_t param);

// Array of command functions indexed by commandID_t
// ALL OF THESE FUNCTIONS SHOULD ACCEPT A PARAMETER OF TYPE uint32_t
// Eg. void NextScreenDisplay(uint32_t param) { ... }
static const commandFunc_t commandFunctions[NUM_CMD_IDS] = {
    [get] = SendGetResponse,
    [CMD_NEXT_SCREEN] = NextScreenDisplay,
    [CMD_PREV_SCREEN] = PrevScreenDisplay,
    [CMD_CHANGE_UNITS] = ChangeUnitsDisplay,
    [CMD_SET_DEBUG_MODE] = SetDebugModeDisplay,
    [CMD_SET_STEP_GOAL_VAL] = SetNewValueGoal,
    [CMD_SET_STEP_GOAL_ADC] = SetNewADCGoal,
    [CMD_RESET_COUNTER] = ResetDeviceHelper,                // Helper function needed as multiple functions called
    [CMD_NOTIFY_GOAL_COMPLETE] = NotifyGoalCompleteDisplay,
    // [CMD_SET_STEP_COUNT] = SetStepCountStepCounter,
    // [CMD_INC_STEP_COUNT] = IncrementStepCounter,
    // [CMD_DEC_STEP_COUNT] = DecrementStepCounter,
};

// Array of strings indexed by enum values
static const char* const commandNames[NUM_CMD_IDS] = {
    [get] = "get",
    [CMD_NEXT_SCREEN] = "CMD_NEXT_SCREEN",
    [CMD_PREV_SCREEN] = "CMD_PREV_SCREEN",
    [CMD_CHANGE_UNITS] = "CMD_CHANGE_UNITS",
    [CMD_SET_DEBUG_MODE] = "CMD_SET_DEBUG_MODE",
    [CMD_SET_STEP_GOAL_VAL] = "CMD_SET_STEP_GOAL_VAL",
    [CMD_SET_STEP_GOAL_ADC] = "CMD_SET_STEP_GOAL_ADC",
    [CMD_RESET_COUNTER] = "CMD_RESET_COUNTER",
    [CMD_NOTIFY_GOAL_COMPLETE] = "CMD_NOTIFY_GOAL_COMPLETE",
    [CMD_SET_STEP_COUNT] = "CMD_SET_STEP_COUNT",
    [CMD_INC_STEP_COUNT] = "CMD_INC_STEP_COUNT",
    [CMD_DEC_STEP_COUNT] = "CMD_DEC_STEP_COUNT",
};

// Array of commands that require parameters
static const bool commandRequiresParam[NUM_CMD_IDS] = {
    [get] = false,
    [CMD_NEXT_SCREEN] = false,
    [CMD_PREV_SCREEN] = false,
    [CMD_CHANGE_UNITS] = false,
    [CMD_SET_DEBUG_MODE] = true, // Requires 0 or 1
    [CMD_SET_STEP_GOAL_VAL] = true, // Requires a value
    [CMD_SET_STEP_GOAL_ADC] = false, // Gets ADC value automatically
    [CMD_RESET_COUNTER] = false, // No param needed
    [CMD_NOTIFY_GOAL_COMPLETE] = false, // No param needed
    [CMD_SET_STEP_COUNT] = true, // Requires a value
    [CMD_INC_STEP_COUNT] = true, // Requires a value
    [CMD_DEC_STEP_COUNT] = true, // Requires a value
};

//*****************************************************************************
// Assertions for commands
//*****************************************************************************
_Static_assert((sizeof(commandFunctions)/sizeof(commandFunctions[0])) == NUM_CMD_IDS,
              "commandFunctions array size must match the number of commands listed (NUM_CMD_IDS in commandID_t)");

_Static_assert((sizeof(commandNames)/sizeof(commandNames[0])) == NUM_CMD_IDS,
              "commandNames array size must match the number of commands listed (NUM_CMD_IDS in commandID_t)");

_Static_assert((sizeof(commandRequiresParam)/sizeof(commandRequiresParam[0])) == NUM_CMD_IDS,
              "commandRequiresParam array size must match the number of commands listed (NUM_CMD_IDS in commandID_t)");

_Static_assert(COMMAND_QUEUE_LENGTH > 0, "COMMAND_QUEUE_LENGTH must be positive");
_Static_assert(COMMAND_QUEUE_LENGTH <= 10, "COMMAND_QUEUE_LENGTH unnecessarily large, consider reducing it");



//*****************************************************************************
// StringToIDCommand - Converts a string command to a commandID_t enum and 
// fills the command_t struct with the ID and parameter.
// Returns true if the command was successfully converted, false otherwise.
//*****************************************************************************
bool StringToIDCommand(const char* str, command_t* cmd) {
    // Split param if needed
    char cmdCopy[MAX_COMMAND_STR_LEN];
    ustrncpy(cmdCopy, str, ustrlen(str) + 1);

    // Check if the string is empty or NULL
    if (str == NULL || *str == '\0') {
        return false;  // empty command
    }

    for (int i = 0; i < NUM_CMD_IDS; i++) {
        if (ustrcmp(cmdCopy, commandNames[i]) == 0) {
            cmd->ID = i;
            return true;
        }
    }
    return false;
}

//*****************************************************************************
// SendCommand - Sends a command to the command queue, called by various sources
// Returns CMD_SUCCESS if the command was successfully sent, or an error code otherwise
//*****************************************************************************
commandStatus_t SendCommand(command_t cmd) {
    if (commandQueue != NULL) {
        if (cmd.ID < NUM_CMD_IDS && commandFunctions[cmd.ID] != CMD_NULL) {

            // If the command requires a parameter but none was given, return an error
            if (cmd.param == UINT32_MAX && commandRequiresParam[cmd.ID]) {
                return CMD_PARAM_ERROR;
            }

            if (xQueueSend(commandQueue, &cmd, 0) == pdPASS) {
                return CMD_SUCCESS;
            } else {
                return CMD_QUEUE_FULL; // Queue is full
            }
        }
    } 
    return CMD_QUEUE_ERROR; // Queue is not initialized or command ID is invalid
}

//*****************************************************************************
// TaskCommand - Task that processes commands from the queue
// This task should be created in the main function or initialization code
//*****************************************************************************
void TaskCommand(void* args) {
    command_t cmd;
    while (1) {
        if (commandQueue != NULL) {
            if (xQueueReceive(commandQueue, &cmd, portMAX_DELAY) == pdPASS) {

                commandFunctions[cmd.ID](cmd.param); // Call the corresponding function with the parameter
                
                status = CMD_SUCCESS; // Command processed successfully
            }
            status = CMD_QUEUE_EMPTY; // Queue is empty, no command to process
        } else {
            // If queue is NULL something went wrong
            status = CMD_QUEUE_ERROR;
            configASSERT(0);
        }
        #ifdef UNIT_TEST
        break; // Break after processing one command for unit tests
        #endif // UNIT_TEST
    }
}

//*****************************************************************************
// InitCommand - Initializes the command manager and creates the command queue
//*****************************************************************************
void InitCommand(void) {
    commandQueue = xQueueCreate(COMMAND_QUEUE_LENGTH, sizeof(command_t));
    
    // Oh no! The queue could not be created.
    configASSERT(commandQueue != NULL);


}

//*****************************************************************************
// ResetDeviceHelper - Helper function to reset the device state
// This function is called by the CMD_RESET_COUNTER command
//*****************************************************************************
static void ResetDeviceHelper(uint32_t param) {
    // Reset the device state, e.g., steps taken, current goal, and flash screen
    //ResetStepCouter();
    NotifyResetDisplay(param);
}

//*****************************************************************************
// Unit Test Functions
//*****************************************************************************
#ifdef UNIT_TEST
QueueHandle_t GetCommandQueue(void) {
    return commandQueue;
}

void ResetCommandQueue(void) {
    commandQueue = NULL;
}

#endif // UNIT_TEST