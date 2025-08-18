#ifndef BUTTON_MANAGER_H_
#define BUTTON_MANAGER_H_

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

#include "device_state.h"

// Init this library
void InitButton(void);

// Run at a fixed rate, modifies the device state according to the user's button and switch inputs
void UpdateStateButton(deviceStateInfo_t* deviceStateInfo);

#endif /* BUTTON_MANAGER_H_ */
