#ifndef ADC_HAL_H_
#define ADC_HAL_H_

// *******************************************************
// 
// adc_hal.h
//
// ADC HAL 
// 
// 
//
// Jack Willson
// Last modified: 10/08/25
// 
// *******************************************************

#include <stdint.h>


// Callback type for ADC completion
typedef void(*adcCompleteCallback_t)(uint32_t value);

// Register a callback for a given ADC channel/configuration
void RegisterHalADC(adcCompleteCallback_t callback);

// Initialize the ADC hardware
void InitHalADC(void);

// Start a conversion for a given ADC channel/configuration
void StartConversionHalADC(void);

#endif //ADC_HAL_H_