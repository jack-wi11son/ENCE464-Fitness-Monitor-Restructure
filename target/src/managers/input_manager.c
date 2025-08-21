// *******************************************************
// 
// input_manager.c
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
#include "FreeRTOS.h"
#include "task.h"
#include "input_manager.h"
#include "input_commands.h"

#include "buttons4_hal.h"
#include "switches_hal.h"


//********************************************************
// Constants and static vars
//********************************************************
#define LONG_PRESS_MS 2000 // Long press time in milliseconds
#define MS_PER_SECOND 1000
#define RATE_BUTTON_HZ 75 // Rate at which the Button task runs, in Hz
#define LONG_PRESS_CYCLES ((LONG_PRESS_MS * RATE_BUTTON_HZ) / MS_PER_SECOND) // Number of cycles for long press detection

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
// Assertions (compile-time checks)
//********************************************************
_Static_assert(RATE_BUTTON_HZ > 0, "Button task rate must be positive");
_Static_assert(LONG_PRESS_CYCLES > 0, "LONG_PRESS_CYCLES must be at least 1");
_Static_assert(LONG_PRESS_MS > 0, "LONG_PRESS_MS must be positive");
_Static_assert(MS_PER_SECOND == 1000, "MS_PER_SECOND should be 1000");


_Static_assert(NUM_BUTS > 0, "There must be at least one button defined");
_Static_assert(sizeof(buttonTrackers)/sizeof(buttonTrackers[0]) == NUM_BUTS,
               "buttonTrackers array size must match NUM_BUTS");


//********************************************************
// Run at a fixed rate, modifies the device's state depending on button presses
//********************************************************
void UpdateStateInput(void)
{
    currentCMD = GetCurrentInputCommands();
    UpdateButtons();
    UpdateSwitch();

    // Enable/Disable test mode
    if (IsUpSwitch() != switchOneUp) {
        switchOneUp = IsUpSwitch();
        if (switchOneUp) {
            // Switch moved up, enable test mode
            SendCommand(currentCMD.switchOneUp);
        } else {
            // Switch moved down, disable test mode
            SendCommand(currentCMD.switchOneDown);
        }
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
void HandleButtonPress(button_t button, command_t shortCmd, command_t longCmd) 
{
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
// TaskButton - Task that processes button and switch inputs
//********************************************************
void TaskInput(void* args) 
{
    TickType_t lastWakeTime = xTaskGetTickCount();
    while (1) {
        UpdateStateInput();
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_BUTTON_HZ));
    }
}

//********************************************************
// Init buttons and switch I/O handlers
//********************************************************
void InitInput(void)
{
    InitButtons();
    InitSwitch();
}