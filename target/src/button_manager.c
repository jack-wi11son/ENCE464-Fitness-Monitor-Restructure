// *******************************************************
// 
// button_manager.c
//
// Modifies the device's state according to the user's button 
// and switch input
// 
//
// Jack Willson
// Last modified: 
// 
// *******************************************************

#include <stdint.h>
#include <stdbool.h>
#include "buttons4.h"
#include "button_manager.h"
#include "switches.h"
#include "step_counter_main.h"
#include "new_goal_reader.h"
#include "command_manager.h"


//********************************************************
// Constants and static vars
//********************************************************
#define LONG_PRESS_CYCLES 20

static uint16_t longPressLeftCount = 0;
static uint16_t longPressRightCount = 0;
static uint16_t longPressUpCount = 0;
static uint16_t longPressDownCount = 0;
static bool allowLongPress = true;
static bool debugMode = false;

// Struct for storing the current command state
static struct commandStruct {
    command_t left;
    command_t right;
    command_t up;
    command_t down;
    command_t leftLong;
    command_t rightLong;
    command_t upLong;
    command_t downLong;
    command_t switchOne;
    command_t switchTwo;
} currentCMD;


void UpdateInputCommands(void)
{
    // Set the current command state
    currentCMD.left.ID = CMD_PREV_SCREEN;
    currentCMD.right.ID = CMD_NEXT_SCREEN;
    currentCMD.up.ID = CMD_CHANGE_UNITS;
    currentCMD.down.ID = CMD_SET_STEP_GOAL_VAL;
    currentCMD.switchOne.ID = CMD_SET_STEP_COUNT;

    // Set the parameters to 0, as they are not used in this case
    currentCMD.left.param = 0;
    currentCMD.right.param = 0;
    currentCMD.up.param = 0;
    currentCMD.down.param = 0;
    currentCMD.switchOne.param = 0;
}


//********************************************************
// Run at a fixed rate, modifies the device's state depending on button presses
//********************************************************
void UpdateStateButton(deviceStateInfo_t* deviceStateInfo)
{
    UpdateButtons();
    UpdateSwitch();

    // Enable/Disable test mode
    if (IsUpSwitch() != debugMode) {
        debugMode = IsUpSwitch();
        SendCommand(currentCMD.switchOne);
    }

    // Changing screens
    if (CheckButton(LEFT) == PUSHED) {
        SendCommand(currentCMD.left);

    }
    
    if (CheckButton(RIGHT) == PUSHED) {
        // Can't use mod, as enums behave like an unsigned int, so (0-1)%n != n-1
        SendCommand(currentCMD.right);
    }

    if (CheckButton(UP) == PUSHED) {
        SendCommand(currentCMD.up);
    } 
    
    if (CheckButton(DOWN) == PUSHED) {
        SendCommand(currentCMD.down);
    }

    // Usage of UP and DOWN buttons
    if (deviceStateInfo -> debugMode) {
        // TEST MODE OPERATION
        if (CheckButton(UP) == PUSHED) {
            deviceStateInfo -> stepsTaken = deviceStateInfo -> stepsTaken + DEBUG_STEP_INCREMENT;
        }

        if (CheckButton(DOWN) == PUSHED) {
            if (deviceStateInfo -> stepsTaken >= DEBUG_STEP_DECREMENT) {
                deviceStateInfo -> stepsTaken = deviceStateInfo -> stepsTaken - DEBUG_STEP_DECREMENT;
            } else {
                deviceStateInfo -> stepsTaken = 0;
            }
        }


    } else {
        // NORMAL OPERATION

        // Changing units
        if (CheckButton(UP) == PUSHED) {
            if (deviceStateInfo -> displayUnits == UNITS_SI) {
                deviceStateInfo -> displayUnits = UNITS_ALTERNATE;
            } else {
                deviceStateInfo -> displayUnits = UNITS_SI;
            }
        }

        // Resetting steps and updating goal with long and short presses
        if ((IsDownButton(DOWN) == true) && (currentDisplayMode != DISPLAY_SET_GOAL) && (allowLongPress)) {
            longPressCount++;
            if (longPressCount >= LONG_PRESS_CYCLES) {
                deviceStateInfo -> stepsTaken = 0;
                FlashMessage("Reset!");
            }
        } else {
            if ((currentDisplayMode == DISPLAY_SET_GOAL) && CheckButton(DOWN) == PUSHED) {
                uint32_t newGoal = GetNewGoal();
                deviceStateInfo -> currentGoal = newGoal;
                deviceStateInfo -> displayMode = DISPLAY_STEPS;

                allowLongPress = false; // Hacky solution: Protection against double-registering as a short press then a long press
            }
            longPressCount = 0;
        }

        if (CheckButton(DOWN) == RELEASED) {
            allowLongPress = true;
        }


    }

}


//********************************************************
// Init buttons and switch I/O handlers
//********************************************************
void InitButton(void)
{
    InitButtons();
    InitSwitch();
}