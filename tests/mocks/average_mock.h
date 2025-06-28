#include "fff.h"
#include "average.h"

#define FFF_AVERAGE_FAKES_LIST(FUNC)         \
    FUNC(average_init)                    \
    FUNC(average_add_value)                   \
    FUNC(average_get)                    \
    FUNC(average_free)      

DECLARE_FAKE_VALUE_FUNC(average_t*, average_init, uint8_t);
DECLARE_FAKE_VOID_FUNC(average_add_value, average_t*, int16_t);
DECLARE_FAKE_VALUE_FUNC(int16_t, average_get, average_t*);
DECLARE_FAKE_VOID_FUNC(average_free, average_t*);
