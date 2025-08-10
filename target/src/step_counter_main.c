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
#include "adc_read.h"
#include "average.h"
#include "FreeRTOS.h"
#include "task.h"

#ifdef SERIAL_PLOTTING_ENABLED
#include "serial_sender.h"
#endif //SERIAL_PLOTTING_ENABLED

#include "accl_manager.h"
#include "display_manager.h"
#include "button_manager.h"

#include "device_state.h"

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

#define TARGET_DISTANCE_DEFAULT 1000

#define POT_SCALE_COEFF 20000/4095 // in steps, adjusting to account for the potentiometer's maximum possible reading
#define MS_PER_SECOND 1000
#define TASK_STACK_SIZE_DEFAULT 512
#define TASK_STACK_SIZE_SERIAL 256

/*******************************************
 *      Local prototypes
 *******************************************/
void InitClock (void);
//void initSysTick (void);
//void initDisplay (void);
//void initAccl (void);
//vector3_t GetDataAccl (void);


/*******************************************
 *      Globals
 *******************************************/

static average_t* average_x;
static average_t* average_y;
static average_t* average_z;
static int16_t x, y, z;
static uint8_t stepHigh;

static deviceStateInfo_t* deviceState; // Omnibus struct that holds loads of info about the device's current state, so it can be updated from any function





/***********************************************************
 * Initialisation functions
 ***********************************************************/
void InitClock (void)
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
void FlashMessage(char* toShow)
{
    deviceState->flashTicksLeft = RATE_DISPLAY_UPDATE_HZ * FLASH_MESSAGE_TIME;

    uint8_t i = 0;
    while (toShow[i] != '\0' && i < MAX_STR_LEN) {
        (deviceState->flashMessage)[i] = toShow[i];

        i++;
    }

    deviceState->flashMessage[i] = '\0';
    
}

void vAssertCalled( const char * pcFile, unsigned long ulLine ) 
{
    (void)pcFile; // unused
    (void)ulLine; // unused
    while (true);
}

void PollADCAndUpdateGoal(void)
{
    vector3_t acc = GetAccl();
        AddValueAverage(average_x, acc.x);
        AddValueAverage(average_y, acc.y);
        AddValueAverage(average_z, acc.z);
        x = AvgRunningAverage(average_x);
        y = AvgRunningAverage(average_y);
        z = AvgRunningAverage(average_z);

        uint16_t combined = sqrt(x*x + y*y + z*z);

        if (combined >= STEP_THRESHOLD_HIGH && stepHigh == false) {
            stepHigh = true;
            deviceState->stepsTaken++;
            if (deviceState->stepsTaken == deviceState->currentGoal && deviceState->flashTicksLeft == 0) {
                FlashMessage("Goal reached!");
            }
        } else if (combined <= STEP_THRESHOLD_LOW) {
            stepHigh = false;
        }
}


/***********************************************************
 * Task functions
 ***********************************************************/

// IO Task
void TaskIO(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        UpdateStateButton(deviceState);
        PollADC();
        

        deviceState->newGoal = ReadADC() * POT_SCALE_COEFF;
        deviceState->newGoal = (deviceState->newGoal / STEP_GOAL_ROUNDING) * STEP_GOAL_ROUNDING;
        if (deviceState->newGoal == 0) {
            deviceState->newGoal = STEP_GOAL_ROUNDING;
        }
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_IO_HZ));
    }
}

// Accelerometer Task
void TaskAccl(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        PollADCAndUpdateGoal();

        if (deviceState->stepsTaken == 0) {
            deviceState->workoutStartTick = xTaskGetTickCount();
        }
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_ACCL_HZ));
    }
}

// Display Task
void TaskDisplay(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        if (deviceState->flashTicksLeft > 0) {
            deviceState->flashTicksLeft--;
        }
        uint16_t secondsElapsed = (xTaskGetTickCount() - deviceState->workoutStartTick) / RATE_SYSTICK_HZ;
        UpdateDisplay(*deviceState, secondsElapsed);
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_DISPLAY_UPDATE_HZ));
    }
}

// Serial Task (if enabled)
#ifdef SERIAL_PLOTTING_ENABLED
void TaskSerial(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        PlotSerial(deviceState->stepsTaken, x, y, z);
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_SERIAL_PLOT_HZ));
    }
}
#endif





/***********************************************************
 * Main Loop
 ***********************************************************/

int main(void)
{

    // Device state
    deviceState = GetDeviceState();
    // Omnibus struct that holds loads of info about the device's current state, so it can be updated from any function
    deviceState->displayMode = DISPLAY_STEPS;
    deviceState->stepsTaken = 0;
    deviceState->currentGoal = TARGET_DISTANCE_DEFAULT;
    deviceState->debugMode = false;
    deviceState->displayUnits= UNITS_SI;
    deviceState->workoutStartTick = 0;
    deviceState->flashTicksLeft = 0;
    deviceState->flashMessage = calloc(MAX_STR_LEN + 1, sizeof(char));


    // Init libs
    InitClock();
    InitDisplay();
    InitButton();
    InitAccl();
    InitADC();
    
    #ifdef SERIAL_PLOTTING_ENABLED
    InitSerial ();
    #endif // SERIAL_PLOTTING_ENABLED


    // Allocate shared resources
    average_x = CreateAverage(DEFAULT_AVERAGE_ACCELEROMETER_SIZE);
    average_y = CreateAverage(DEFAULT_AVERAGE_ACCELEROMETER_SIZE);
    average_z = CreateAverage(DEFAULT_AVERAGE_ACCELEROMETER_SIZE);
    stepHigh = false;
    
    // Fitness Monitor 1.0 initialisation
    // ...
    xTaskCreate(TaskIO, "TaskIO", TASK_STACK_SIZE_DEFAULT, NULL, 1, NULL);
    xTaskCreate(TaskAccl, "TaskAccl", TASK_STACK_SIZE_DEFAULT, NULL, 1, NULL);
    xTaskCreate(TaskDisplay, "TaskDisplay", TASK_STACK_SIZE_DEFAULT, NULL, 1, NULL);

    #ifdef SERIAL_PLOTTING_ENABLED
    xTaskCreate(TaskSerial, "TaskSerial", TASK_STACK_SIZE_SERIAL, NULL, 1, NULL);
    #endif // SERIAL_PLOTTING_ENABLED


    vTaskStartScheduler();
    return 0; // Should never reach here
   
}






