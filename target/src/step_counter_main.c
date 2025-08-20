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
#include "driverlib/sysctl.h"
#include "FreeRTOS.h"
#include "task.h"

#ifdef SERIAL_PLOTTING_ENABLED
#include "serial_hal.h"
#endif

#include "error_blink_hal.h"

#include "display_manager.h"
#include "input_manager.h"
#include "serial_manager.h"
#include "command_manager.h"
#include "step_manager.h"
#include "goal_manager.h"


// This should get disolved
#include "step_counter_main.h"

/**********************************************************
 * Constants and types
 **********************************************************/

#define RATE_ACCL_HZ 200


#ifdef SERIAL_PLOTTING_ENABLED
#define RATE_SERIAL_PLOT_HZ 100
#endif // SERIAL_PLOTTING_ENABLED

#define MS_PER_SECOND 1000

#define STEP_THRESHOLD_HIGH 270
#define STEP_THRESHOLD_LOW 235
#define DEFAULT_AVERAGE_ACCELEROMETER_SIZE 20

#define TARGET_DISTANCE_DEFAULT 1000


#define TASK_STACK_SIZE_DEFAULT 512
#define TASK_STACK_SIZE_SERIAL 256
#define TASK_PRIORITY_DEFAULT 1


//*****************************************************************************
// Assertions (compile-time sanity checks)
//*****************************************************************************
_Static_assert(TASK_STACK_SIZE_DEFAULT >= configMINIMAL_STACK_SIZE, "Default task stack too small");

_Static_assert(DEFAULT_AVERAGE_ACCELEROMETER_SIZE > 0, "Average buffer size must be positive");

_Static_assert(MS_PER_SECOND == 1000, "Im pretty sure theres 1000ms in a second :)");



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
    
    // Blink LED forever (never returns)
    ErrorBlinkForever();
}


// Serial Task (if enabled)
#ifdef SERIAL_PLOTTING_ENABLED
void TaskSerialPlot(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    while (1) {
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
    // Fitness Monitor 2.0 initialisation
    // Init libs
    InitClock();
    InitDisplay();
    InitInput();
    InitAccl();
    InitGoal();
    
    InitCommand();
    InitSerial();
    StepCounter_Init();
    

    xTaskCreate(TaskStepCounter, "TaskStepCounter", TASK_STACK_SIZE_DEFAULT, NULL, TASK_PRIORITY_DEFAULT + 1, NULL); // Priority may need increased to ensure constant delta t for polling
    xTaskCreate(TaskDisplay, "TaskDisplay", TASK_STACK_SIZE_DEFAULT, NULL, TASK_PRIORITY_DEFAULT, NULL);

    xTaskCreate(TaskSerial, "Serial_Task", TASK_STACK_SIZE_DEFAULT, NULL, TASK_PRIORITY_DEFAULT, NULL);
    xTaskCreate(TaskCommand, "Command_Task", configMINIMAL_STACK_SIZE, NULL, TASK_PRIORITY_DEFAULT, NULL);
    xTaskCreate(TaskInput, "TaskButton", TASK_STACK_SIZE_DEFAULT, NULL, TASK_PRIORITY_DEFAULT, NULL);
    xTaskCreate(TaskGoal, "TaskGoal", TASK_STACK_SIZE_DEFAULT, NULL, TASK_PRIORITY_DEFAULT, NULL);


    // Eventually remove this!!!
    #ifdef SERIAL_PLOTTING_ENABLED
    xTaskCreate(TaskSerialPlot, "TaskSerialPlot", TASK_STACK_SIZE_SERIAL, NULL, TASK_PRIORITY_DEFAULT, NULL);
    #endif // SERIAL_PLOTTING_ENABLED


    vTaskStartScheduler();
    return 0; // Should never reach here
   
}






