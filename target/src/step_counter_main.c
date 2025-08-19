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
// #define SERIAL_PLOTTING_ENABLED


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
#include "new_goal_reader.h"
#include "average.h"
#include "FreeRTOS.h"
#include "task.h"

#ifdef UNIT_TEST
#include "serial_hal.h"
#endif

#include "accl_manager.h"
#include "display_manager.h"
#include "input_manager.h"
#include "serial_manager.h"
#include "command_manager.h"
#include "step_manager.h"

#include "device_state.h"

#include "step_counter_main.h"

/**********************************************************
 * Constants and types
 **********************************************************/

#define RATE_IO_HZ 75
#define RATE_ACCL_HZ 200


#ifdef SERIAL_PLOTTING_ENABLED
#define RATE_SERIAL_PLOT_HZ 100
#endif // SERIAL_PLOTTING_ENABLED

#define MS_PER_SECOND 1000
#define RATE_DISPLAY_UPDATE_HZ 5

#define STEP_THRESHOLD_HIGH 270
#define STEP_THRESHOLD_LOW 235
#define DEFAULT_AVERAGE_ACCELEROMETER_SIZE 20

#define TARGET_DISTANCE_DEFAULT 1000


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
void TaskIO(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        UpdateStateButton();
        UpdateGoal();
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_IO_HZ));
    }
}

// Accelerometer Task
void TaskAccl(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        vector3_t acc = GetAccl();
        StepCounter_UpdateFromAccl(acc);

        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_ACCL_HZ));
    }
}



// Serial Task (if enabled)
#ifdef SERIAL_PLOTTING_ENABLED
void TaskSerial(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
        PlotSerial(StepCounter_GetSteps(), StepCounter_GetX(), StepCounter_GetY(), StepCounter_GetZ());
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_SERIAL_PLOT_HZ));
    }
}
#endif





/***********************************************************
 * Main Loop
 ***********************************************************/

int main(void)
{
    // Init libs
    InitClock();
    InitDisplay();
    InitButton();
    InitAccl();
    InitGoal();
    
    InitCommand();
    InitSerial();
    StepCounter_Init();


    // Allocate shared resources
    
    // Fitness Monitor 1.0 initialisation
    // ...
    xTaskCreate(TaskIO, "TaskIO", TASK_STACK_SIZE_DEFAULT, NULL, 1, NULL);
    xTaskCreate(TaskAccl, "TaskAccl", TASK_STACK_SIZE_DEFAULT, NULL, 1, NULL);
    xTaskCreate(TaskDisplay, "TaskDisplay", TASK_STACK_SIZE_DEFAULT, NULL, 1, NULL);


    // Eventually remove this!!!
    #ifdef SERIAL_PLOTTING_ENABLED
    xTaskCreate(TaskSerial, "TaskSerial", TASK_STACK_SIZE_SERIAL, NULL, 1, NULL);
    #endif // SERIAL_PLOTTING_ENABLED


    vTaskStartScheduler();
    return 0; // Should never reach here
   
}








