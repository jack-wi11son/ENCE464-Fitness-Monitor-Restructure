#include "fff.h"
#include "average.h"

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_AVERAGE_FAKES_LIST(FUNC) \
    FUNC(average_create)               \
    FUNC(average_add_value)          \
    FUNC(average_running_avg)                \
    FUNC(average_free)      

DECLARE_FAKE_VALUE_FUNC(average_t*, average_create, uint16_t);
DECLARE_FAKE_VOID_FUNC(average_add_value, average_t*, int16_t);
DECLARE_FAKE_VALUE_FUNC(int16_t, average_running_avg, average_t*);
DECLARE_FAKE_VOID_FUNC(average_free, average_t*);
