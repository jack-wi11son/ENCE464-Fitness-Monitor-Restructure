#include <stdint.h>

/**
 * The same interface is used in production and test code
 * This is because unit.c depends directly on dependency.h
 * through a #include. However, we can use our build system
 * to exclude dependency.c from build and let FFF define the
 * implementation for these functions instead, through 
 * dependency_mock.c.
 */
void dependency_void_function(void);
void dependency_arg_function(char*, uint32_t);
uint32_t dependency_value_function(void);