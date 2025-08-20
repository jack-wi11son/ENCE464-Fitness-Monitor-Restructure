#ifndef DISPLAY_MANAGER_H_
#define DISPLAY_MANAGER_H_

// *******************************************************
// 
// display_manager.h
//
// Handles drawing to the device's screen, given its current state
//
//
// Mae Cradock
// Last modified:  20/08/25
// 
// *******************************************************

//#include "step_counter_main.h"
#include "device_state.h"

#define DISPLAY_WIDTH 16

typedef enum {
    ALIGN_LEFT = 0,
    ALIGN_CENTRE,
    ALIGN_RIGHT,
} textAlignment_t;

// typedef struct {
//     uint32_t stepsTaken;
//     uint32_t currentGoal;
//     uint32_t newGoal;
//     uint16_t secondsElapsed;
// } stepsInfo_t;

typedef enum {
    DISPLAY_STEPS = 0,
    DISPLAY_DISTANCE,
    DISPLAY_SET_GOAL,
    DISPLAY_NUM_STATES, // Automatically enumerates to the number of display states there can be
} displayMode_t;

void InitDisplay(void); // Initalize the display
void UpdateDisplay(deviceStateInfo_t deviceState, uint16_t secondsElapsed); // Update the display, given the device's state and the length of the current workout
void TaskDisplay(void* args);


// Should be a return void with a uint32_t param as to follow the command manager
// function pointer type
void NextScreenDisplay(uint32_t param);
void PrevScreenDisplay(uint32_t param);
void ChangeUnitsDisplay(uint32_t param);
void SetDebugModeDisplay(uint32_t param);
void NotifyGoalCompleteDisplay(uint32_t param);
void NotifyResetDisplay(uint32_t param);


displayMode_t GetModeDisplay(void);
bool GetDebugModeDisplay(void);

char* GetStepUnitStrDisplay(void);
char* GetDistUnitStrDisplay(void);
char* GetModeStrDisplay(void);
char* GetDebugModeStrDisplay(void);

#endif /* DISPLAY_MANAGER_H_ */
