#include "fff.h"
#include "adc_hal.h"

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_ADC_HAL_FAKES_LIST(FUNC) \
    FUNC(adc_hal_register)               \
    FUNC(adc_hal_init)          \
    FUNC(adc_hal_start_conversion) 

DECLARE_FAKE_VOID_FUNC(adc_hal_register, adc_complete_callback_t);
DECLARE_FAKE_VOID_FUNC(adc_hal_init);
DECLARE_FAKE_VOID_FUNC(adc_hal_start_conversion);
