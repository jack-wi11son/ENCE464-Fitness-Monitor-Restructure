#ifndef SWITCHES_H_
#define SWITCHES_H_

// *******************************************************
// switches_hal.h
//
// Header file for switch reading module
// 
// Daniel Rabbidge, Mae Cradock
// Last modified: 13/08/25
//
// *******************************************************

#include <stdint.h>
#include <stdbool.h>

// Debounce algorithm: A state machine is associated with the switch.
// A state change occurs only after NUM_SW_POLLS consecutive polls have
// read the pin in the opposite condition, before the state changes and
// a flag is set.  Set NUM_SW_POLLS according to the polling rate.

// *******************************************************
// InitSwitch: Initialise the variables associated with the switch
// defined by the constants above.
void InitSwitch (void);


// *******************************************************
// UpdateSwitch: Function designed to be called regularly. It polls the switch
// and updates variables associated with the switch if
// necessary.
 void UpdateSwitch (void);


// *******************************************************
// Function that returns the state of the switch. Used to abstract GPIO function calls in other modules
bool IsUpSwitch(void);

#endif /*SWITCHES_H_*/
