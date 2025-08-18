// *******************************************************
// 
// button_manager.c
//
// Queues Commands from the input command module based
// on button and switch state.
// 
//
// Mae Cradock
// Last modified: 18/08/2025
// 
// *******************************************************

#include <stdint.h>
#include <stdbool.h>
#include "buttons4.h"
#include "button_manager.h"
#include "switches.h"
#include "step_counter_main.h"
#include "input_commands.h"

#include "serial_hal.h"

//********************************************************
// Constants and static vars
//********************************************************
#define LONG_PRESS_CYCLES 150

typedef enum butNames button_t;

// Struct for tracking button presses short and long
typedef struct {
    uint16_t pressCount;
    bool pressed;
} buttonPressTracker_t;



static bool switchOneUp = false;
static buttonPressTracker_t buttonTrackers[NUM_BUTS]; // LEFT, RIGHT, UP, DOWN

static inputCMD_t currentCMD;

void HandleButtonPress(button_t button, command_t shortCmd, command_t longCmd);



//********************************************************
// Run at a fixed rate, modifies the device's state depending on button presses
//********************************************************
void UpdateStateButton(void)
{
    currentCMD = GetCurrentInputCommands();
    UpdateButtons();
    UpdateSwitch();

    // Enable/Disable test mode
    if (IsUpSwitch() != switchOneUp) {
        switchOneUp = IsUpSwitch();
        SendCommand(currentCMD.switchOne);
    }

    // Handle each button
    HandleButtonPress(LEFT, currentCMD.left, currentCMD.leftLong);
    HandleButtonPress(RIGHT, currentCMD.right, currentCMD.rightLong);
    HandleButtonPress(UP, currentCMD.up, currentCMD.upLong);
    HandleButtonPress(DOWN, currentCMD.down, currentCMD.downLong);


}

//********************************************************
// Handle button press logic for short and long presses
//********************************************************
void HandleButtonPress(button_t button, command_t shortCmd, command_t longCmd) {
    buttonPressTracker_t* tracker = &buttonTrackers[button];

    if (IsDownButton(button)) {
        // Button is being held
        tracker->pressCount++;
        tracker->pressed = true;

        // Long press detection
        if (tracker->pressCount >= LONG_PRESS_CYCLES && longCmd.ID != CMD_NULL) {
            SendCommand(longCmd);

            // Prevent double-registering as short press
            tracker->pressCount = 0;
            tracker->pressed = false;
        }
    } 
    else if (tracker->pressed) {
        // Button was just released
        if (tracker->pressCount > 0 && tracker->pressCount < LONG_PRESS_CYCLES && shortCmd.ID != CMD_NULL) {
            SendCommand(shortCmd);
        }

        // Reset tracker
        tracker->pressCount = 0;
        tracker->pressed = false;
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