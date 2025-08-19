#include "fff.h"
#include "display_manager.h"

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_AVERAGE_FAKES_LIST(FUNC) \
    FUNC(NextScreenDisplay)               \
    FUNC(PrevScreenDisplay)               \
    FUNC(ChangeUnitsDisplay)              \
    FUNC(SetDebugModeDisplay)              \
    FUNC(NotifyResetDisplay)               \
    FUNC(NotifyGoalCompleteDisplay)        \



DECLARE_FAKE_VOID_FUNC(NextScreenDisplay, uint32_t);
DECLARE_FAKE_VOID_FUNC(PrevScreenDisplay, uint32_t);
DECLARE_FAKE_VOID_FUNC(ChangeUnitsDisplay, uint32_t);
DECLARE_FAKE_VOID_FUNC(SetDebugModeDisplay, uint32_t);
DECLARE_FAKE_VOID_FUNC(NotifyResetDisplay, uint32_t);
DECLARE_FAKE_VOID_FUNC(NotifyGoalCompleteDisplay, uint32_t);

DECLARE_FAKE_VALUE_FUNC(displayMode_t, GetModeDisplay);
DECLARE_FAKE_VALUE_FUNC(bool, GetDebugModeDisplay);

DECLARE_FAKE_VALUE_FUNC(char*, GetStepUnitStrDisplay);
DECLARE_FAKE_VALUE_FUNC(char*, GetDistUnitStrDisplay);
DECLARE_FAKE_VALUE_FUNC(char*, GetModeStrDisplay);
DECLARE_FAKE_VALUE_FUNC(char*, GetDebugModeStrDisplay);