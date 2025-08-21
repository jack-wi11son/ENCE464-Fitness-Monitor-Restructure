// *******************************************************
// 
// input_commands.c
//
// An interface for managing input commands for buttons and switches
// depending on the display state
// 
//
// Mae Cradock
// Last modified: 18/08/2025
// 
// *******************************************************

#include <stddef.h>
#include "input_commands.h"
#include "display_manager.h"

#define DEBUG_STEP_INCREMENT 100
#define DEBUG_STEP_DECREMENT 500

typedef struct {
    displayMode_t mode;
    bool debug;
    inputCMD_t cmds;
} InputCommandMap;

static const InputCommandMap inputCommandMap[] = {
    // DISPLAY_STEPS
    { DISPLAY_STEPS, false, {
        .left  = { CMD_PREV_SCREEN, 0 },
        .right = { CMD_NEXT_SCREEN, 0 },
        .up    = { CMD_CHANGE_UNITS, 0 },
        .downLong = { CMD_RESET_COUNTER, 0 },
        .switchOneUp = { CMD_SET_DEBUG_MODE, 1 },
        .switchOneDown = { CMD_SET_DEBUG_MODE, 0 },
    }},
    { DISPLAY_STEPS, true, {
        .left  = { CMD_PREV_SCREEN, 0 },
        .right = { CMD_NEXT_SCREEN, 0 },
        .up    = { CMD_INC_STEP_COUNT, DEBUG_STEP_INCREMENT },
        .down  = { CMD_DEC_STEP_COUNT, DEBUG_STEP_DECREMENT },
        .upLong    = { CMD_INC_STEP_COUNT, DEBUG_STEP_INCREMENT },
        .downLong  = { CMD_DEC_STEP_COUNT, DEBUG_STEP_DECREMENT },
        .switchOneUp = { CMD_SET_DEBUG_MODE, 1 },
        .switchOneDown = { CMD_SET_DEBUG_MODE, 0 },
    }},

    // DISPLAY_DISTANCE
    { DISPLAY_DISTANCE, false, {
        .left  = { CMD_PREV_SCREEN, 0 },
        .right = { CMD_NEXT_SCREEN, 0 },
        .up    = { CMD_CHANGE_UNITS, 0 },
        .downLong = { CMD_RESET_COUNTER, 0 },
        .switchOneUp = { CMD_SET_DEBUG_MODE, 1 },
        .switchOneDown = { CMD_SET_DEBUG_MODE, 0 },
    }},
    { DISPLAY_DISTANCE, true, {
        .left  = { CMD_PREV_SCREEN, 0 },
        .right = { CMD_NEXT_SCREEN, 0 },
        .up    = { CMD_INC_STEP_COUNT, DEBUG_STEP_INCREMENT },
        .down  = { CMD_DEC_STEP_COUNT, DEBUG_STEP_DECREMENT },
        .upLong    = { CMD_INC_STEP_COUNT, DEBUG_STEP_INCREMENT },
        .downLong  = { CMD_DEC_STEP_COUNT, DEBUG_STEP_DECREMENT },
        .switchOneUp = { CMD_SET_DEBUG_MODE, 1 },
        .switchOneDown = { CMD_SET_DEBUG_MODE, 0 },
    }},

    // DISPLAY_SET_GOAL
    { DISPLAY_SET_GOAL, false, {
        .left     = { CMD_PREV_SCREEN, 0 },
        .right    = { CMD_NEXT_SCREEN, 0 },
        .up       = { CMD_CHANGE_UNITS, 0 },
        .down     = { CMD_SET_STEP_GOAL_ADC, 0 },
        .switchOneUp = { CMD_SET_DEBUG_MODE, 1 },
        .switchOneDown = { CMD_SET_DEBUG_MODE, 0 },
    }},
    { DISPLAY_SET_GOAL, true, {
        .left     = { CMD_PREV_SCREEN, 0 },
        .right    = { CMD_NEXT_SCREEN, 0 },
        .up    = { CMD_INC_STEP_COUNT, DEBUG_STEP_INCREMENT },
        .down  = { CMD_DEC_STEP_COUNT, DEBUG_STEP_DECREMENT },
        .upLong    = { CMD_INC_STEP_COUNT, DEBUG_STEP_INCREMENT },
        .downLong  = { CMD_DEC_STEP_COUNT, DEBUG_STEP_DECREMENT },
        .switchOneUp = { CMD_SET_DEBUG_MODE, 1 },
        .switchOneDown = { CMD_SET_DEBUG_MODE, 0 },
    }},
};

inputCMD_t GetCurrentInputCommands(void)
{

    // Get the current display mode
    displayMode_t displayMode = GetModeDisplay();
    bool debugMode = GetDebugModeDisplay();

    for (size_t i = 0; i < sizeof(inputCommandMap)/sizeof(inputCommandMap[0]); i++) {
        if (inputCommandMap[i].mode == displayMode &&
            inputCommandMap[i].debug == debugMode) {
            return inputCommandMap[i].cmds;
        }
    }

    // Fallback if nothing matches, maybe throw error LED
    inputCMD_t empty = {0};
    return empty;

}