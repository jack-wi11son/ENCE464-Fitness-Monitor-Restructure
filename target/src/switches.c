/*
 * Module to read values from the Orbit Board toggle switches
 * Created 21/4/22
 * Author: Daniel Rabbidge
 * Based on the structure of buttons4.c by P.J Bones
 *
 * FitnessThur9-1
 */

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/debug.h"
#include "inc/tm4c123gh6pm.h"  // Board specific defines (for PF0)
#include "switches.h"


// *******************************************************
// Globals to module
// *******************************************************
static bool swState;	// Corresponds to the electrical state
static uint8_t swCount;
static bool swFlag;
//static bool SW_normal;   // Corresponds to the electrical state

// *******************************************************
// InitSwitch: Initialise the variables associated with SW1
void InitSwitch (void)
{
	// UP button (active HIGH)
    SysCtlPeripheralEnable (SW1_PERIPH);
    GPIOPinTypeGPIOInput (SW1_PORT_BASE, SW1_PIN);
    GPIOPadConfigSet (SW1_PORT_BASE, SW1_PIN, GPIO_STRENGTH_2MA, GPIO_PIN_TYPE_STD_WPD);
//    SW_normal = SW1_NORMAL;

    swState = SW1_NORMAL;
    swCount = 0;
    swFlag = false;
}


// *******************************************************
// UpdateSwitch: Function designed to be called regularly. It polls the switch and changes its state with debouncing
// Debounce algorithm: A state machine is associated with each button.
// A state change occurs only after NUM_SW_POLLS consecutive polls have
// read the pin in the opposite condition, before the state changes and
// a flag is set.  Set NUM_SW_POLLS according to the polling rate.
void UpdateSwitch (void)
{
    bool swValue;

    // Read the pins; true means HIGH, false means LOW
    swValue = (GPIOPinRead (SW1_PORT_BASE, SW1_PIN) == SW1_PIN);


    if (swValue != swState)
    {
        swCount++;
        if (swCount >= NUM_SW_POLLS)
        {
            swState = swValue;
            swFlag = true;    // Reset by call to CheckButton()
            swCount = 0;
        }
    }
    else
        swCount = 0;

}




//A function that returns the switch state in order to abstract GPIO functions in other modules
bool IsUpSwitch(void) {
    return swState;
}
