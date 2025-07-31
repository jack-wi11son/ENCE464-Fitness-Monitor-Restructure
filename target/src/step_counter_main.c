/*
 * Step_Counter_Main.c
 *
 *  Created on: 23/03/2022
 *      Authors: Matthew Suter, Daniel Rabbidge, Timothy Preston-Marshall
 *
 *  Main code for the ENCE361 step counter project
 *
 *  FitnessThur9-1
 */

// Comment this out to disable serial plotting
//#define SERIAL_PLOTTING_ENABLED


#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "inc/hw_memmap.h"
#include "inc/hw_types.h"
#include "inc/hw_ints.h"
#include "driverlib/gpio.h"
#include "driverlib/sysctl.h"
#include "driverlib/systick.h"
#include "driverlib/debug.h"
#include "driverlib/pin_map.h"
#include "utils/ustdlib.h"
#include "stdio.h"
#include "stdlib.h"
#include "utils/ustdlib.h"
#include "acc.h"
#include "math.h"
#include "ADC_read.h"
#include "average.h"
#include "FreeRTOS.h"
#include "task.h"

#ifdef SERIAL_PLOTTING_ENABLED
#include "serial_sender.h"
#endif //SERIAL_PLOTTING_ENABLED

#include "accl_manager.h"
#include "display_manager.h"
#include "button_manager.h"

#include "step_counter_main.h"

/**********************************************************
 * Constants and types
 **********************************************************/
#define RATE_SYSTICK_HZ 1000
#define RATE_IO_HZ 75
#define RATE_ACCL_HZ 200
#define RATE_DISPLAY_UPDATE_HZ 5
#define FLASH_MESSAGE_TIME 2 // seconds

#ifdef SERIAL_PLOTTING_ENABLED
#define RATE_SERIAL_PLOT_HZ 100
#endif // SERIAL_PLOTTING_ENABLED


#define STEP_GOAL_ROUNDING 100
#define STEP_THRESHOLD_HIGH 270
#define STEP_THRESHOLD_LOW 235
#define DEFAULT_AVERAGE_ACCELEROMETER_SIZE 20
#define DEFAULT_AVERAGE_POTENTIOMETER_SIZE 10

#define TARGET_DISTANCE_DEFAULT 1000

#define POT_SCALE_COEFF 20000/4095 // in steps, adjusting to account for the potentiometer's maximum possible reading

/*******************************************
 *      Local prototypes
 *******************************************/
void initClock (void);
void initSysTick (void);
void initDisplay (void);
void initAccl (void);
vector3_t getAcclData (void);


/*******************************************
 *      Globals
 *******************************************/
deviceStateInfo_t deviceState; // Stored as one global so it can be accessed by other helper libs within this main module
static average_t* average_x;
static average_t* average_y;
static average_t* average_z;
static int16_t x, y, z;
static uint8_t stepHigh;
static average_t* average_potentiometer;
static int16_t average_pot_value;



/***********************************************************
 * Initialisation functions
 ***********************************************************/
void initClock (void)
{
    // Set the clock rate to 80 MHz
    SysCtlClockSet ( SYSCTL_SYSDIV_2_5 | SYSCTL_USE_PLL | SYSCTL_OSC_MAIN |
                   SYSCTL_XTAL_16MHZ);
}


/***********************************************************
 * Helper functions
 ***********************************************************/
// Read the current systick value, without mangling the data
unsigned long readCurrentTick(void)
{
    return xTaskGetTickCount();
}



// Flash a message onto the screen, overriding everything else
void flashMessage(char* toShow)
{
    deviceState.flashTicksLeft = RATE_DISPLAY_UPDATE_HZ * FLASH_MESSAGE_TIME;

    uint8_t i = 0;
    while (toShow[i] != '\0' && i < MAX_STR_LEN) {
        (deviceState.flashMessage)[i] = toShow[i];

        i++;
    }

    deviceState.flashMessage[i] = '\0';
    
}

void vAssertCalled( const char * pcFile, unsigned long ulLine ) 
{
    (void)pcFile; // unused
    (void)ulLine; // unused
    while (true);
}


/***********************************************************
 * Task functions
 ***********************************************************/

// IO Task
void ioTask(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        btnUpdateState(&deviceState);
        pollADC();
        average_add_value(average_potentiometer, readADC());
        average_pot_value = average_running_avg(average_potentiometer);

        deviceState.newGoal = average_pot_value * POT_SCALE_COEFF;
        deviceState.newGoal = (deviceState.newGoal / STEP_GOAL_ROUNDING) * STEP_GOAL_ROUNDING;
        if (deviceState.newGoal == 0) {
            deviceState.newGoal = STEP_GOAL_ROUNDING;
        }
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(1000 / RATE_IO_HZ));
    }
}

// Accelerometer Task
void acclTask(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        vector3_t acc = acclGet();
        average_add_value(average_x, acc.x);
        average_add_value(average_y, acc.y);
        average_add_value(average_z, acc.z);
        x = average_running_avg(average_x);
        y = average_running_avg(average_y);
        z = average_running_avg(average_z);

        uint16_t combined = sqrt(x*x + y*y + z*z);

        if (combined >= STEP_THRESHOLD_HIGH && stepHigh == false) {
            stepHigh = true;
            deviceState.stepsTaken++;
            if (deviceState.stepsTaken == deviceState.currentGoal && deviceState.flashTicksLeft == 0) {
                flashMessage("Goal reached!");
            }
        } else if (combined <= STEP_THRESHOLD_LOW) {
            stepHigh = false;
        }

        if (deviceState.stepsTaken == 0) {
            deviceState.workoutStartTick = xTaskGetTickCount();
        }
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(1000 / RATE_ACCL_HZ));
    }
}

// Display Task
void displayTask(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        if (deviceState.flashTicksLeft > 0) {
            deviceState.flashTicksLeft--;
        }
        uint16_t secondsElapsed = (xTaskGetTickCount() - deviceState.workoutStartTick) / RATE_SYSTICK_HZ;
        displayUpdate(deviceState, secondsElapsed);
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(1000 / RATE_DISPLAY_UPDATE_HZ));
    }
}

// Serial Task (if enabled)
#ifdef SERIAL_PLOTTING_ENABLED
void serialTask(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        SerialPlot(deviceState.stepsTaken, x, y, z);
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(1000 / RATE_SERIAL_PLOT_HZ));
    }
}
#endif





/***********************************************************
 * Main Loop
 ***********************************************************/

int main(void)
{

    // Device state
    // Omnibus struct that holds loads of info about the device's current state, so it can be updated from any function
    deviceState.displayMode = DISPLAY_STEPS;
    deviceState.stepsTaken = 0;
    deviceState.currentGoal = TARGET_DISTANCE_DEFAULT;
    deviceState.debugMode = false;
    deviceState.displayUnits= UNITS_SI;
    deviceState.workoutStartTick = 0;
    deviceState.flashTicksLeft = 0;
    deviceState.flashMessage = calloc(MAX_STR_LEN + 1, sizeof(char));


    // Init libs
    initClock();
    displayInit();
    btnInit();
    acclInit();
    initADC();
    
    #ifdef SERIAL_PLOTTING_ENABLED
    SerialInit ();
    #endif // SERIAL_PLOTTING_ENABLED


    // Allocate shared resources
    average_x = average_create(DEFAULT_AVERAGE_ACCELEROMETER_SIZE);
    average_y = average_create(DEFAULT_AVERAGE_ACCELEROMETER_SIZE);
    average_z = average_create(DEFAULT_AVERAGE_ACCELEROMETER_SIZE);
    average_potentiometer = average_create(DEFAULT_AVERAGE_POTENTIOMETER_SIZE);
    stepHigh = false;
    
    // Fitness Monitor 1.0 initialisation
    // ...
    xTaskCreate(ioTask, "ioTask", 512, NULL, 1, NULL);
    xTaskCreate(acclTask, "acclTask", 512, NULL, 1, NULL);
    xTaskCreate(displayTask, "displayTask", 512, NULL, 1, NULL);

    #ifdef SERIAL_PLOTTING_ENABLED
    xTaskCreate(serialTask, "serialTask", 256, NULL, 1, NULL);
    #endif // SERIAL_PLOTTING_ENABLED


    vTaskStartScheduler();
    return 0; // Should never reach here
   
}






