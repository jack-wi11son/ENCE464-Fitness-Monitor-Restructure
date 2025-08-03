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
    FUNC(average_create)               \
    FUNC(average_add_value)          \
    FUNC(average_running_avg)                \
    FUNC(average_free)      

DECLARE_FAKE_VALUE_FUNC(average_t*, average_create, uint16_t);
DECLARE_FAKE_VOID_FUNC(adc_hal_register, average_t*, int16_t);
DECLARE_FAKE_VOID_FUNC(adc_hal_init, void);
DECLARE_FAKE_VOID_FUNC(adc_hal_start_conversion, void);
