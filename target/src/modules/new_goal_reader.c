//*****************************************************************************
//
// new_goal_reader.c - interrupt-driven ADC interface that creates a new  step goal
//
// Adapted from ADCdemo1.c by P.J. Bones (UCECE)
//
//*****************************************************************************
// Based on the 'convert' series from 2016
//*****************************************************************************

#include <stdint.h>
#include <stdbool.h>
#include "adc_hal.h"
#include "average.h"
#include "FreeRTOS.h"
#include "semphr.h"

//*****************************************************************************
// Constants
//*****************************************************************************
#define POTENTIOMETER_AVERAGE_BUF_SIZE 10
#define ADC_BASE 0 // Base address for ADC0, adjust as needed

#define STEP_GOAL_ROUNDING 100
#define POT_SCALE_COEFF 20000/4095 // in steps, adjusting to account for the potentiometer's maximum possible reading

//*****************************************************************************
// Static variables
//*****************************************************************************
static uint32_t adcValue;
static average_t* potentiometerBuffer = NULL;
static int16_t averagePotValue;
static uint32_t newGoal = 0;           // Value from the potentiometer, processed to give a new goal
static SemaphoreHandle_t newGoalMutex;

extern void vAssertCalled(const char * pcFile, unsigned long ulLine);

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
// UpdateGoal - Reads the potentiometer value and updates the new goal in device state
//*****************************************************************************
void UpdateGoal(void)
{

    PollADC();
    
    xSemaphoreTake(newGoalMutex, portMAX_DELAY);
    newGoal = ReadADC() * POT_SCALE_COEFF;
    newGoal = (newGoal / STEP_GOAL_ROUNDING) * STEP_GOAL_ROUNDING;
    if (newGoal == 0) {
        newGoal = STEP_GOAL_ROUNDING;
    }
    xSemaphoreGive(newGoalMutex);
}

//*****************************************************************************
// GetNewGoal - Returns the new goal value
//*****************************************************************************
uint32_t GetNewGoal(void) 
{

    xSemaphoreTake(newGoalMutex, portMAX_DELAY);
    uint32_t currentGoal = newGoal;
    xSemaphoreGive(newGoalMutex);
    return currentGoal; // Return the processed new goal value
}


//*****************************************************************************
// Initialisation functions for the Goal reader
//*****************************************************************************
void InitGoal (void)
{
    InitHalADC();
    RegisterHalADC(CallbackADC);
    newGoalMutex = xSemaphoreCreateMutex();
    // Create the average buffer for the potentiometer
    potentiometerBuffer = CreateAverage(POTENTIOMETER_AVERAGE_BUF_SIZE);
    configASSERT(potentiometerBuffer != NULL); // Ensure the average buffer was created successfully
}