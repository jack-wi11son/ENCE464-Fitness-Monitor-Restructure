#include "adc_hal_mock.h"

DEFINE_FAKE_VOID_FUNC(RegisterHalADC, adcCompleteCallback_t);
DEFINE_FAKE_VOID_FUNC(InitHalADC);
DEFINE_FAKE_VOID_FUNC(StartConversionHalADC);
