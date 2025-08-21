// *******************************************************
// 
// switches.c
//
// Module to read values from the Orbit Board toggle switches
//
// Daniel Rabbidge, Mae Cradock
// Last modified: 13/08/25
// 
// *******************************************************

#include <stdint.h>
#include <stdbool.h>
#include "inc/hw_memmap.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "switches_hal.h"

//*****************************************************************************
// Constants
//*****************************************************************************
//enum SWNames {UP = 0, DOWN, LEFT, RIGHT, NUM_BUTS};
enum SWStates {SW_UP = 0, SW_DOWN, SW_NO_CHANGE};
// SW1
#define SW1_PERIPH  SYSCTL_PERIPH_GPIOA
#define SW1_PORT_BASE  GPIO_PORTA_BASE
#define SW1_PIN  GPIO_PIN_7
#define SW1_NORMAL  false

#define NUM_SW_POLLS 3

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
bool IsUpSwitch(void) 
{
    return swState;
}
