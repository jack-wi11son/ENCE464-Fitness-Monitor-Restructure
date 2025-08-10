//*****************************************************************************
//
// ADC_read.c - interrupt-driven ADC interface that samples with AIN0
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
static average_t* potentiometer_buffer;
static int16_t average_pot_value;

//*****************************************************************************
//
// The interrupt handler for the for SysTick interrupt.
//
//*****************************************************************************
void pollADC(void)
{
    // Start the ADC conversion for the specified channel
    adc_hal_start_conversion();
    // g_ulSampCnt++;
}

void adc_callback(uint32_t value) {
    adcValue = value; // Store for later use
}

//*****************************************************************************
// Initialisation functions for the ADC
//*****************************************************************************

void initADC (void)
{
    adc_hal_init();
    adc_hal_register(adc_callback);

    // Create the average buffer for the potentiometer
    potentiometer_buffer = average_create(POTENTIOMETER_AVERAGE_BUF_SIZE);

}

uint32_t readADC() {
    average_add_value(potentiometer_buffer, adcValue);
    average_pot_value = average_running_avg(potentiometer_buffer);
    return average_pot_value;
}

