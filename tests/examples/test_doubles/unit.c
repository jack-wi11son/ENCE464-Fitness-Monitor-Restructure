#include <string.h>

#include "dependency.h"

/* Static variables */
uint32_t dummy_var = 3;

/**** Functions under test ****
* Foo, bar and baz are functions we want to test the 
* behaviour of. They are the equivalent of the unit 
* under test. As you can see, these functions *depend* 
* on the functions we made test doubles for.
*/
void foo(void)
{
    dependency_void_function();
    dependency_void_function();
}

void bar(void)
{
    char string[] = "123456789";
    dependency_arg_function(string, strlen(string));
}

uint32_t baz(void)
{
    uint32_t temp = dependency_value_function();
    return temp * 2;
}
