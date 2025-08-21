#include "step_manager_mock.h"

DEFINE_FAKE_VOID_FUNC(InitStep);
DEFINE_FAKE_VOID_FUNC(ResetStep);
DEFINE_FAKE_VALUE_FUNC(uint32_t, GetStep);


DEFINE_FAKE_VALUE_FUNC(uint32_t, DistanceStep);
DEFINE_FAKE_VOID_FUNC(TaskStep, void*);
DEFINE_FAKE_VOID_FUNC(SetStepCountStep, uint32_t);
DEFINE_FAKE_VOID_FUNC(IncrementStep, uint32_t);
DEFINE_FAKE_VOID_FUNC(DecrementStep, uint32_t);
