/*
 * display_manager.h
 *
 * Handles drawing to the device's screen, given its current state
 *
 *  Created on: 23/03/2022
 *      Author: Matthew Suter
 *
 *  FitnessThur9-1
 */

#ifndef DISPLAY_MANAGER_H_
#define DISPLAY_MANAGER_H_

//#include "step_counter_main.h"
#include "device_state.h"

#define DISPLAY_WIDTH 16

typedef enum {
    ALIGN_LEFT = 0,
    ALIGN_CENTRE,
    ALIGN_RIGHT,
} textAlignment_t;

typedef struct {
    uint32_t stepsTaken;
    uint32_t currentGoal;
    uint32_t newGoal;
    uint16_t secondsElapsed;
    displayMode_t displayMode;
} stepsInfo_t;


void InitDisplay(void); // Initalize the display
void UpdateDisplay(deviceStateInfo_t deviceState, uint16_t secondsElapsed); // Update the display, given the device's state and the length of the current workout

// Test for commands
// Should be a return void with a uint32_t param as to follow the command manager
// function pointer type
void NextScreenDisplay(uint32_t param);
void PrevScreenDisplay(uint32_t param);
void ChangeUnitsDisplay(uint32_t param);


#endif /* DISPLAY_MANAGER_H_ */
