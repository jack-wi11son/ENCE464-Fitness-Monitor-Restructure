#include "fff.h"
#include "serial_hal.h"

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_SERIAL_HAL_FAKES_LIST(FUNC) \
    FUNC(InitSerialHal)               \
    FUNC(SendBlockingSerialHal)               \
    FUNC(SendNonBlockingSerialHal)              \
    FUNC(ReceiveBlockingSerialHal)              \
    FUNC(ReceiveNonBlockingSerialHal)               \
    FUNC(PlotSerialHal)        \



DECLARE_FAKE_VOID_FUNC(InitSerialHal);
DECLARE_FAKE_VOID_FUNC(SendBlockingSerialHal, const char*);
DECLARE_FAKE_VALUE_FUNC(uint32_t, SendNonBlockingSerialHal, const char*);
DECLARE_FAKE_VALUE_FUNC(uint32_t, ReceiveBlockingSerialHal, char*, uint32_t);
DECLARE_FAKE_VALUE_FUNC(uint32_t, ReceiveNonBlockingSerialHal, char*, uint32_t);
DECLARE_FAKE_VOID_FUNC(PlotSerialHal, int16_t, int16_t, int16_t, int16_t);
