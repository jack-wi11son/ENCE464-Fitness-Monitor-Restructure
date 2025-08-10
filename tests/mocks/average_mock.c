#include "average_mock.h"

DEFINE_FAKE_VALUE_FUNC(average_t*, average_create, uint16_t);
DEFINE_FAKE_VOID_FUNC(average_add_value, average_t*, int16_t);
DEFINE_FAKE_VALUE_FUNC(int16_t, average_running_avg, average_t*);
DEFINE_FAKE_VOID_FUNC(average_free, average_t*);
