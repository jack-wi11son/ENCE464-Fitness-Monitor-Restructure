//*****************************************************************************
//
// goal_manager.c - interrupt-driven ADC interface that creates a new step goal
// and stores a current goal.
//
// Adapted from ADCdemo1.c by P.J. Bones (UCECE)
// Jack Willson
// Last modified:  20/08/25
//
//*****************************************************************************
// Based on the 'convert' series from 2016
//*****************************************************************************

#include <stdint.h>
#include <stdbool.h>
#include "adc_hal.h"
#include "average.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define POTENTIOMETER_AVERAGE_BUF_SIZE 10
#define ADC_BASE 0 // Base address for ADC0, adjust as needed
#define RATE_GOAL_HZ 60
#define MS_PER_SECOND 1000
#define INITIAL_GOAL 1000 // Initial goal in steps

#define STEP_GOAL_ROUNDING 100
#define POT_SCALE_COEFF 20000/4095 // in steps, adjusting to account for the potentiometer's maximum possible reading

//*****************************************************************************
// Static variables
//*****************************************************************************
static uint32_t adcValue;
static average_t* potentiometerBuffer = NULL;
static int16_t averagePotValue;
static uint32_t newGoal;           // Value from the potentiometer, processed to give a new goal
static uint32_t currentGoal;
static SemaphoreHandle_t newGoalMutex;

extern void vAssertCalled(const char * pcFile, unsigned long ulLine);


//*****************************************************************************
// Assertions (compile-time sanity checks)
//*****************************************************************************
_Static_assert(POTENTIOMETER_AVERAGE_BUF_SIZE > 0, "Potentiometer average buffer size must be positive");
_Static_assert(STEP_GOAL_ROUNDING > 0, "Step goal rounding must be positive");
_Static_assert(POT_SCALE_COEFF > 0, "Pot scale coefficient must be positive");
_Static_assert(RATE_GOAL_HZ > 0, "Goal update rate must be positive");

//*****************************************************************************
// PollADC - Starts the ADC conversion for the potentiometer
//*****************************************************************************
void PollADC(void)
{
    // Start the ADC conversion for the specified channel
    StartConversionHalADC();
    // g_ulSampCnt++;
}


//*****************************************************************************
// CallbackADC - Callback function to handle ADC conversion completion
//*****************************************************************************
void CallbackADC(uint32_t value) 
{
    adcValue = value; // Store as a global variable
}


//*****************************************************************************
// ReadADC - Reads the ADC value from the potentiometer and processes it
//*****************************************************************************
uint32_t ReadADC() 
{
    AddValueAverage(potentiometerBuffer, adcValue);
    averagePotValue = AvgRunningAverage(potentiometerBuffer);
    return averagePotValue;
}

//*****************************************************************************
// SetNewADCGoal - Sets the new goal based on the ADC value
//*****************************************************************************
void SetNewADCGoal(uint32_t param) 
{
    xSemaphoreTake(newGoalMutex, portMAX_DELAY);
    currentGoal = newGoal;
    xSemaphoreGive(newGoalMutex);
}

//*****************************************************************************
// SetNewValueGoal - Sets the new goal based on a direct value input
//*****************************************************************************
void SetNewValueGoal(uint32_t param)
{
    xSemaphoreTake(newGoalMutex, portMAX_DELAY);
    currentGoal = param;
    xSemaphoreGive(newGoalMutex);
}

//*****************************************************************************
// GetCurrentGoal - Returns the current goal value
//*****************************************************************************
uint32_t GetCurrentGoal(void)
{
    xSemaphoreTake(newGoalMutex, portMAX_DELAY);
    uint32_t tempGoal = currentGoal;
    xSemaphoreGive(newGoalMutex);
    return tempGoal; // Return the set goal value
}

//*****************************************************************************
// GetNewGoal - Returns the new goal value from the ADC
//*****************************************************************************
uint32_t GetNewGoal(void)
{
    xSemaphoreTake(newGoalMutex, portMAX_DELAY);
    uint32_t tempGoal = newGoal;
    xSemaphoreGive(newGoalMutex);
    return tempGoal; // Return the live ADC value processed into a goal
}

void ResetGoal(void)
{
    xSemaphoreTake(newGoalMutex, portMAX_DELAY);
    currentGoal = INITIAL_GOAL;
    xSemaphoreGive(newGoalMutex);
}

//*****************************************************************************
// UpdateGoal - Reads the potentiometer value and updates the new goal in device state
//*****************************************************************************
void UpdateGoal(void)
{
    xSemaphoreTake(newGoalMutex, portMAX_DELAY);
    newGoal = ReadADC() * POT_SCALE_COEFF;
    newGoal = (newGoal / STEP_GOAL_ROUNDING) * STEP_GOAL_ROUNDING;
    if (newGoal == 0) {
        newGoal = STEP_GOAL_ROUNDING;
    }
    xSemaphoreGive(newGoalMutex);
}

//*****************************************************************************
// TaskGoal - Periodically updates the goal value average buffer from the ADC
//*****************************************************************************
void TaskGoal(void* args)
{
    TickType_t lastWakeTime = xTaskGetTickCount();
    while (1) {
        UpdateGoal();
        PollADC(); // Trigger ADC conversion for the next cycle
        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_GOAL_HZ));

        #ifdef UNIT_TEST
        break;
        #endif // UNIT_TEST
    }
}

//*****************************************************************************
// Initialisation functions for the Goal reader
//*****************************************************************************
void InitGoal (void)
{
    InitHalADC();
    RegisterHalADC(CallbackADC);
    newGoalMutex = xSemaphoreCreateMutex();

    currentGoal = INITIAL_GOAL;
    newGoal = INITIAL_GOAL;

    // Create the average buffer for the potentiometer
    potentiometerBuffer = CreateAverage(POTENTIOMETER_AVERAGE_BUF_SIZE);
    configASSERT(potentiometerBuffer != NULL); // Ensure the average buffer was created successfully
}