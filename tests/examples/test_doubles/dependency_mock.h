#include "fff.h"

// Strictly speaking, this include is not required,
// but I like to add it so that the compiler gives 
// an error if the function signatures don't match.
#include "dependency.h"

/**** Mock declarations ****
* These macros take the function signatures required
* and declare the corresponding test doubles. They also
* declare fake objects (structs) so that our test can
* read and manipulate the behaviour of test doubles. 
* The test double function implementations are defined
* using slightly different macros in dependency_mock.c.
*/
DECLARE_FAKE_VOID_FUNC(dependency_void_function);
DECLARE_FAKE_VOID_FUNC(dependency_arg_function, char*, uint32_t);
DECLARE_FAKE_VALUE_FUNC(uint32_t, dependency_value_function);