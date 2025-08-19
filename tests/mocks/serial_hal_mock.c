#include "serial_hal_mock.h"

DEFINE_FAKE_VOID_FUNC(InitSerialHal);
DEFINE_FAKE_VOID_FUNC(SendBlockingSerialHal, const char*);
DEFINE_FAKE_VALUE_FUNC(uint32_t, SendNonBlockingSerialHal, const char*);
DEFINE_FAKE_VALUE_FUNC(uint32_t, ReceiveBlockingSerialHal, char*, uint32_t);
DEFINE_FAKE_VALUE_FUNC(uint32_t, ReceiveNonBlockingSerialHal, char*, uint32_t);
DEFINE_FAKE_VOID_FUNC(PlotSerialHal, int16_t, int16_t, int16_t, int16_t);