#include "adc_hal_mock.h"

DEFINE_FAKE_VOID_FUNC(adc_hal_register, adc_complete_callback_t);
DEFINE_FAKE_VOID_FUNC(adc_hal_init);
DEFINE_FAKE_VOID_FUNC(adc_hal_start_conversion);
