#include "fff.h"
#include <stdbool.h>
#include <stdint.h>
#include "driverlib/adc.h"
#include "inc/hw_memmap.h"

#define FFF_ADC_FAKES_LIST(FUNC)        \
    FUNC(ADCProcessorTrigger)           \
    FUNC(ADCSequenceDataGet)            \
    FUNC(ADCIntClear)                   \
    FUNC(ADCSequenceStepConfigure)      \
    FUNC(ADCSequenceConfigure)          \
    FUNC(ADCSequenceEnable)             \
    FUNC(ADCIntRegister)                \
    FUNC(ADCIntEnable)                  

typedef void (*void_function_ptr_type)(void);

DECLARE_FAKE_VOID_FUNC(ADCProcessorTrigger, uint32_t, uint32_t);
DECLARE_FAKE_VALUE_FUNC(int32_t, ADCSequenceDataGet, uint32_t, uint32_t, uint32_t *);
DECLARE_FAKE_VOID_FUNC(ADCIntClear, uint32_t, uint32_t);
DECLARE_FAKE_VOID_FUNC(ADCSequenceStepConfigure, uint32_t, uint32_t, uint32_t, uint32_t);
DECLARE_FAKE_VOID_FUNC(ADCSequenceConfigure, uint32_t, uint32_t, uint32_t, uint32_t);
DECLARE_FAKE_VOID_FUNC(ADCSequenceEnable, uint32_t, uint32_t);
DECLARE_FAKE_VOID_FUNC(ADCIntRegister, uint32_t, uint32_t, void_function_ptr_type);
DECLARE_FAKE_VOID_FUNC(ADCIntEnable, uint32_t, uint32_t);
