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
    FUNC(RegisterHalADC)               \
    FUNC(InitHalADC)          \
    FUNC(StartConversionHalADC) 

DECLARE_FAKE_VOID_FUNC(RegisterHalADC, adcCompleteCallback_t);
DECLARE_FAKE_VOID_FUNC(InitHalADC);
DECLARE_FAKE_VOID_FUNC(StartConversionHalADC);
