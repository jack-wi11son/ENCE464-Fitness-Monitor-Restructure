#ifndef COMMAND_MANAGER_H_
#define COMMAND_MANAGER_H_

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

#include <stdint.h>
#include <stdbool.h>

#ifdef UNIT_TEST
#include "freertos_mock.h"
#endif

typedef enum {
    CMD_NEXT_SCREEN,           // Cycle to next display screen
    CMD_PREV_SCREEN,           // Cycle to previous display screen
    CMD_SELECT_DISPLAY_MODE,   // Choose steps or distance display
    CMD_SELECT_UNITS,          // Change units (e.g., km/miles)
    CMD_SET_STEP_GOAL,         // Set a new step goal
    CMD_RESET_COUNTER,         // Reset device state/data
    CMD_NOTIFY_GOAL_COMPLETE,  // Notify user goal is completed
    CMD_ENTER_TEST_MODE,       // Enter test mode
    CMD_EXIT_TEST_MODE,        // Exit test mode
    CMD_SET_STEP_COUNT,        // Directly set step count (test mode)
    CMD_SET_DISTANCE,          // Directly set distance (test mode)
    NUM_CMD_IDS,             // Total number of command types
} commandID_t;

typedef struct {
    commandID_t ID;
    uint32_t param;
} command_t;

typedef enum {
    CMD_SUCCESS,       // Command was successfully sent
    CMD_QUEUE_FULL,    // Queue is full
    CMD_QUEUE_EMPTY,   // Queue is empty
    CMD_QUEUE_ERROR    // Queue is uninitialized or other error
} commandStatus_t;

// Called by sources
bool StringToIDCommand(const char* str, command_t* cmd);
commandStatus_t SendCommand(command_t cmd);

// Processes commands from the command queue
//void TaskCommand(void* params);

// Initializes the command manager, creating necessary queues and tasks
void InitCommand(void);


#ifdef UNIT_TEST
QueueHandle_t GetCommandQueue(void);
void* GetTaskCommandFunction(void);
void ResetCommandQueue(void);
void* GetProcessCommandFunction(void);
#endif // UNIT_TEST

#endif // COMMAND_MANAGER_H_