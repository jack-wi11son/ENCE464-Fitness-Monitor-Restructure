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
// Last modified:  
// 
// *******************************************************

//#include "step_counter_main.h"
#include "device_state.h"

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


void InitDisplay(void); // Initalize the display
void UpdateDisplay(deviceStateInfo_t deviceState, uint16_t secondsElapsed); // Update the display, given the device's state and the length of the current workout
void TaskDisplay(void* args);

#define DISPLAY_WIDTH 16

#endif /* DISPLAY_MANAGER_H_ */
