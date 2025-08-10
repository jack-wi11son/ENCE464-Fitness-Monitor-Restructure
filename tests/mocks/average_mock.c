#include "average_mock.h"

DEFINE_FAKE_VALUE_FUNC(average_t*, CreateAverage, uint16_t);
DEFINE_FAKE_VOID_FUNC(AddValueAverage, average_t*, int16_t);
DEFINE_FAKE_VALUE_FUNC(int16_t, AvgRunningAverage, average_t*);
DEFINE_FAKE_VOID_FUNC(FreeAverage, average_t*);
