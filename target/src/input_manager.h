#ifndef INPUT_MANAGER_H_
#define INPUT_MANAGER_H_

// *******************************************************
// 
// input_manager.h
//
// Queues Commands from the input command module based
// on button and switch state.
// 
//
// Mae Cradock
// Last modified: 18/08/2025
// 
// *******************************************************

#include "device_state.h"

// Init this library
void InitButton(void);

// Run at a fixed rate, modifies the device state according to the user's button and switch inputs
void UpdateStateButton(void);

#endif /* INPUT_MANAGER_H_ */
