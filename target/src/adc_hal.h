#ifndef ADC_HAL_H_
#define ADC_HAL_H_

#include <stdint.h>


// Callback type for ADC completion
typedef void(*adc_complete_callback_t)(uint32_t value);

// Register a callback for a given ADC channel/configuration
void adc_hal_register(adc_complete_callback_t callback);

// Initialize the ADC hardware
void adc_hal_init(void);

// Start a conversion for a given ADC channel/configuration
void adc_hal_start_conversion(void);

#endif //ADC_HAL_H_