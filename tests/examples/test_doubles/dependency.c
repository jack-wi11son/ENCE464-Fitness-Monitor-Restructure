/**
 * This is the "real" dependency implementation.
 * This will exist in our production codebase,
 * but will be intentionally excluded from the 
 * test build for our unit under test.
 */

#include <stdint.h>

void dependency_void_function(void)
{

}

void dependency_arg_function(uint32_t*, uint32_t)
{

}

uint32_t dependency_value_function(void)
{
    return 23;
}