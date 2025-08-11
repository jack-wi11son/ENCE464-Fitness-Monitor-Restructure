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
    FUNC(CreateAverage)               \
    FUNC(AddValueAverage)          \
    FUNC(AvgRunningAverage)                \
    FUNC(FreeAverage)      

DECLARE_FAKE_VALUE_FUNC(average_t*, CreateAverage, uint16_t);
DECLARE_FAKE_VOID_FUNC(AddValueAverage, average_t*, int16_t);
DECLARE_FAKE_VALUE_FUNC(int16_t, AvgRunningAverage, average_t*);
DECLARE_FAKE_VOID_FUNC(FreeAverage, average_t*);
