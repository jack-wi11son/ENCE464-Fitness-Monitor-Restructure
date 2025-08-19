#include "display_manager_mock.h"

DEFINE_FAKE_VOID_FUNC(NextScreenDisplay, uint32_t);
DEFINE_FAKE_VOID_FUNC(PrevScreenDisplay, uint32_t);
DEFINE_FAKE_VOID_FUNC(ChangeUnitsDisplay, uint32_t);
DEFINE_FAKE_VOID_FUNC(SetDebugModeDisplay, uint32_t);
DEFINE_FAKE_VOID_FUNC(NotifyResetDisplay, uint32_t);
DEFINE_FAKE_VOID_FUNC(NotifyGoalCompleteDisplay, uint32_t);

DEFINE_FAKE_VALUE_FUNC(displayMode_t, GetModeDisplay);
DEFINE_FAKE_VALUE_FUNC(bool, GetDebugModeDisplay);

DEFINE_FAKE_VALUE_FUNC(char*, GetStepUnitStrDisplay);
DEFINE_FAKE_VALUE_FUNC(char*, GetDistUnitStrDisplay);
DEFINE_FAKE_VALUE_FUNC(char*, GetModeStrDisplay);
DEFINE_FAKE_VALUE_FUNC(char*, GetDebugModeStrDisplay);