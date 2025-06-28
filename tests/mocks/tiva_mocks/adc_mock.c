#include "adc_mock.h"

typedef void (*void_function_ptr_type)(void);

DEFINE_FAKE_VOID_FUNC(ADCProcessorTrigger, uint32_t, uint32_t);
DEFINE_FAKE_VALUE_FUNC(int32_t, ADCSequenceDataGet, uint32_t, uint32_t, uint32_t *);
DEFINE_FAKE_VOID_FUNC(ADCIntClear, uint32_t, uint32_t);
DEFINE_FAKE_VOID_FUNC(ADCSequenceStepConfigure, uint32_t, uint32_t, uint32_t, uint32_t);
DEFINE_FAKE_VOID_FUNC(ADCSequenceConfigure, uint32_t, uint32_t, uint32_t, uint32_t);
DEFINE_FAKE_VOID_FUNC(ADCSequenceEnable, uint32_t, uint32_t);
DEFINE_FAKE_VOID_FUNC(ADCIntRegister, uint32_t, uint32_t, void_function_ptr_type);
DEFINE_FAKE_VOID_FUNC(ADCIntEnable, uint32_t, uint32_t);
