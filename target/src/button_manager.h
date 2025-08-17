#ifndef BUTTON_MANAGER_H_
#define BUTTON_MANAGER_H_

// *******************************************************
// 
// button_manager.h
//
// Modifies the device's state according to the user's button 
// and switch input
// 
//
// Jack Willson
// Last modified: 
// 
// *******************************************************

#include "device_state.h"

// Init this library
void InitButton(void);

// Run at a fixed rate, modifies the device state according to the user's button and switch inputs
void UpdateStateButton(deviceStateInfo_t* deviceStateInfo);

#endif /* BUTTON_MANAGER_H_ */
