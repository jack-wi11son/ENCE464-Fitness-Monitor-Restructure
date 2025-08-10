//*****************************************************************************
//
// adc_read.c - interrupt-driven ADC interface that samples with AIN0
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

//*****************************************************************************
// Constants
//*****************************************************************************
#define POTENTIOMETER_AVERAGE_BUF_SIZE 10
#define ADC_BASE 0 // Base address for ADC0, adjust as needed

//*****************************************************************************
// Static variables
//*****************************************************************************
static uint32_t adcValue;
static average_t* potentiometerBuffer;
static int16_t averagePotValue;

//*****************************************************************************
//
// The interrupt handler for the for SysTick interrupt.
//
//*****************************************************************************
void PollADC(void)
{
    // Start the ADC conversion for the specified channel
    StartConversionHalADC();
    // g_ulSampCnt++;
}

void CallbackADC(uint32_t value) {
    adcValue = value; // Store for later use
}

//*****************************************************************************
// Initialisation functions for the ADC
//*****************************************************************************

void InitADC (void)
{
    InitHalADC();
    RegisterHalADC(CallbackADC);

    // Create the average buffer for the potentiometer
    potentiometerBuffer = CreateAverage(POTENTIOMETER_AVERAGE_BUF_SIZE);

}

uint32_t ReadADC() {
    AddValueAverage(potentiometerBuffer, adcValue);
    averagePotValue = AvgRunningAverage(potentiometerBuffer);
    return averagePotValue;
}

