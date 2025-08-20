#ifndef INPUT_COMMANDS_H_
#define INPUT_COMMANDS_H_

// *******************************************************
// 
// input_commands.c
//
// An interface for managing input commands for buttons and switches
// 
// 
//
// Mae Cradock
// Last modified: 18/08/2025
// 
// *******************************************************

#include <stdint.h>
#include "command_manager.h"

// Struct for storing the current command state
typedef struct inputCommandStruct {
    command_t left;
    command_t right;
    command_t up;
    command_t down;
    command_t leftLong;
    command_t rightLong;
    command_t upLong;
    command_t downLong;
    command_t switchOneUp;
    command_t switchOneDown;
    command_t switchTwoUp;
    command_t switchTwoDown;
} inputCMD_t;

inputCMD_t GetCurrentInputCommands(void);

#endif // INPUT_COMMANDS_H_