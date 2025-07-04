#include "fff.h"
#include <stdbool.h>
#include <stdint.h>
#include "driverlib/sysctl.h"

/**
 * This is the mock file for the TIVAWARE sysctl functions.
 * This is limited to the functions currently in use for testing. 
 * If more functions in this library file are used as 
 * dependendencies, the corresponding mock declarations and 
 * definitions should be added.
 */

#define FFF_SYSCTL_FAKES_LIST(FUNC)     \
    FUNC(SysCtlPeripheralEnable)        \
    FUNC(SysCtlPeripheralReady)

DECLARE_FAKE_VOID_FUNC(SysCtlPeripheralEnable, uint32_t);
DECLARE_FAKE_VALUE_FUNC(bool, SysCtlPeripheralReady, uint32_t);
