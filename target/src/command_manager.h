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
// Last modified:  12/08/2025
// 
// *******************************************************

#include <stdint.h>
#include <stdbool.h>

#ifdef UNIT_TEST
#include "freertos_mock.h"
#endif

typedef enum {
    CMD_NULL,                  // No command
    get,                       // Get device data and send JSON (e.g., steps, distance)
    CMD_NEXT_SCREEN,           // Cycle to next display screen
    CMD_PREV_SCREEN,           // Cycle to previous display screen
    CMD_CHANGE_UNITS,          // Change units (e.g., km/miles, steps/dist)
    CMD_SET_DEBUG_MODE,
    CMD_SET_STEP_GOAL_VAL,     // Set a new step goal
    CMD_SET_STEP_GOAL_ADC,      // Set a new step goal using ADC value
    CMD_RESET_COUNTER,         // Reset device state/data
    CMD_NOTIFY_GOAL_COMPLETE,  // Notify user goal is completed ******UNSURE IF THIS IS NEEDED
    CMD_SET_STEP_COUNT,        // Directly set step count
    CMD_INC_STEP_COUNT,         // Increment step count
    CMD_DEC_STEP_COUNT,         // Decrement step count
    NUM_CMD_IDS,               // Total number of command types
} commandID_t;

typedef struct {
    commandID_t ID;
    uint32_t param;
} command_t;

typedef enum {
    CMD_SUCCESS,       // Command was successfully sent
    CMD_PARAM_ERROR,   // Parameter error (e.g., invalid value)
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