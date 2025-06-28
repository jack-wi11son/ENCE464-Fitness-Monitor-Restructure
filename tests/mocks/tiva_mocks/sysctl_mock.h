#include "fff.h"
#include <stdbool.h>
#include <stdint.h>
#include "driverlib/sysctl.h"

#define FFF_SYSCTL_FAKES_LIST(FUNC)     \
    FUNC(SysCtlPeripheralEnable)        \
    FUNC(SysCtlPeripheralReady)

DECLARE_FAKE_VOID_FUNC(SysCtlPeripheralEnable, uint32_t);
DECLARE_FAKE_VALUE_FUNC(bool, SysCtlPeripheralReady, uint32_t);
