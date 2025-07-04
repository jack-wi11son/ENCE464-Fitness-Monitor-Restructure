#include "fff.h"
#include "dependency_mock.h"

/**** Mock implementations ****
* Each of these is a mock (test double) for a dependency 
* function. The FFF macros take a function prototype and
* generate a special implementation that allows us to 
* manipulate the behaviour of each call we make to these 
* functions in real time. This way, we can generate the
* scenarios we need to test the code that depends on
* these. Typically, the real implementations for these
* these functions are in the production code (dependency.c),
* but we intentionally exclude them from the test build.
*/
DEFINE_FAKE_VOID_FUNC(dependency_void_function);
DEFINE_FAKE_VOID_FUNC(dependency_arg_function, char*, uint32_t);
DEFINE_FAKE_VALUE_FUNC(uint32_t, dependency_value_function);