#include "fff.h"
#include "step_manager.h"

#define FFF_DISPLAY_FAKES_LIST(FUNC) \
    FUNC(InitStep)               \
    FUNC(ResetStep)               \
    FUNC(GetStep)              \
    FUNC(TaskStep)              \
    FUNC(DistanceStep)               \
    FUNC(SetStepCountStep)        \
    FUNC(IncrementStep)        \
    FUNC(DecrementStep)        \



DECLARE_FAKE_VOID_FUNC(InitStep);
DECLARE_FAKE_VOID_FUNC(ResetStep);
DECLARE_FAKE_VOID_FUNC(TaskStep, void*);
DECLARE_FAKE_VOID_FUNC(SetStepCountStep, uint32_t);
DECLARE_FAKE_VOID_FUNC(IncrementStep, uint32_t);
DECLARE_FAKE_VOID_FUNC(DecrementStep, uint32_t);

DECLARE_FAKE_VALUE_FUNC(uint32_t, GetStep);
DECLARE_FAKE_VALUE_FUNC(uint32_t, DistanceStep);
