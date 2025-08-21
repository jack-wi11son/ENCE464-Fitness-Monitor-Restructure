// *******************************************************
// 
// adc_hal_tiva.c
//
// ADC HAL for Tiva C Series
// 
// 
//
// Jack Willson
// Last modified: 10/08/25
// 
// *******************************************************

// Includes for ADC HAL on Tiva C Series
// This file provides an interface for ADC operations on Tiva C Series microcontrollers.
#include <stdbool.h>
#include <stddef.h>
#include "adc_hal.h"
#include "inc/hw_memmap.h"
#include "driverlib/adc.h"
#include "driverlib/sysctl.h"

// Static variables
static uint32_t adcValue; // Variable to hold the ADC value

static adcCompleteCallback_t registeredCallback = NULL;

//*****************************************************************************
//
// The handler for the ADC conversion complete interrupt.
//
//*****************************************************************************
void IntHandlerADC(void)
{
	// Get the single sample from ADC0.  ADC_BASE is defined in
	// inc/hw_memmap.h
	ADCSequenceDataGet(ADC0_BASE, 3, &adcValue);
	//
	// Clean up, clearing the interrupt
	ADCIntClear(ADC0_BASE, 3);
    if (registeredCallback) {
        registeredCallback(adcValue);
    }
}

// Registers a callback for ADC conversion complete and sets up the interrupt
void RegisterHalADC(adcCompleteCallback_t callback) 
{
    registeredCallback = callback;
    // Register the ISR with TivaWare as usual
    ADCIntRegister(ADC0_BASE, 3, IntHandlerADC);
    
    // Enable interrupts for ADC0 sequence 3 (clears any outstanding interrupts)
    ADCIntEnable(ADC0_BASE, 3);
}

// Initializes the ADC hardware and configures sequence 3
void InitHalADC(void)
{
    // The ADC0 peripheral must be enabled for configuration and use.
    SysCtlPeripheralEnable(SYSCTL_PERIPH_ADC0);

    // Wait for the peripheral to finish enabling before doing anything else
    while(!SysCtlPeripheralReady(SYSCTL_PERIPH_ADC0)) {
        continue;
    }

    // Enable sample sequence 3 with a processor signal trigger.  Sequence 3
    // will do a single sample when the processor sends a signal to start the
    // conversion.
    ADCSequenceConfigure(ADC0_BASE, 3, ADC_TRIGGER_PROCESSOR, 0);

    //
    // Configure step 0 on sequence 3.  Sample channel 0 (ADC_CTL_CH0) in
    // single-ended mode (default) and configure the interrupt flag
    // (ADC_CTL_IE) to be set when the sample is done.  Tell the ADC logic
    // that this is the last conversion on sequence 3 (ADC_CTL_END).  Sequence
    // 3 has only one programmable step.  Sequence 1 and 2 have 4 steps, and
    // sequence 0 has 8 programmable steps.  Since we are only doing a single
    // conversion using sequence 3 we will only configure step 0.  For more
    // on the ADC sequences and steps, refer to the LM3S1968 datasheet.
    ADCSequenceStepConfigure(ADC0_BASE, 3, 0, ADC_CTL_CH0 | ADC_CTL_IE |
                             ADC_CTL_END);

    //
    // Since sample sequence 3 is now configured, it must be enabled.
    ADCSequenceEnable(ADC0_BASE, 3);

}

void StartConversionHalADC(void)
{
    // Trigger the ADC conversion for a single sample
    ADCProcessorTrigger(ADC0_BASE, 3);

}
