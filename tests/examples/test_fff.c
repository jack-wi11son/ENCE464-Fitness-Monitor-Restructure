#include <stdio.h>

#include "fff.h"
#include "unity.h"

DEFINE_FFF_GLOBALS;

/* Static variables */
uint32_t dummy_var = 3;

/**** Mocks ****
* Each of these is a mock (test double) for a dependency 
* function. The FFF macros take a function prototype and
* generate a special implementation that allows us to 
* manipulate the behaviour of each call we make to these 
* functions in real time. This way, we can generate the
* scenarios we need to test the code that depends on
* these. Typically, there are also real implementations 
* to these functions in the production code, but we 
* intentionally exclude them from the test build for 
* testing purposes.
*/
FAKE_VOID_FUNC(dependency_void_function);
FAKE_VOID_FUNC(dependency_arg_function, uint32_t*, uint32_t);
FAKE_VALUE_FUNC(uint32_t, dependency_value_function);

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
    dependency_arg_function(&dummy_var, dummy_var);
}

uint32_t baz(void)
{
    uint32_t temp = dependency_value_function();
    return temp * 2;
}


/**** Unity setup/teardown ****
* We need to reset the state of these test doubles
* between each test case so the interaction of a previous
* test case doesn't affect the state of the test doubles
* during the current test.
*/
void setUp(void)
{
    RESET_FAKE(dependency_void_function);
    RESET_FAKE(dependency_arg_function);
    RESET_FAKE(dependency_value_function);
    FFF_RESET_HISTORY();
}

void tearDown(void)
{
}

/**** Test cases ****
 * Here are the test cases that control and get information from
 * the test doubles to test the behaviour of the functions under
 * test.
 */
void test_foo_calls_its_dependency_twice(void)
{
    // Act: when our function is called
    foo();

    // Assert: it calls its dependency twice
    TEST_ASSERT_EQUAL(2, dependency_void_function_fake.call_count);
}

void test_bar_passes_the_correct_arguments_to_its_dependency(void)
{
    // Act: when our function is called
    bar();

    // Assert: it calls the dependency function with the correct arguments
    TEST_ASSERT_EQUAL_PTR(&dummy_var, dependency_arg_function_fake.arg0_val);
    TEST_ASSERT_EQUAL(dummy_var, dependency_arg_function_fake.arg1_val);
}

void test_baz_returns_the_return_value_of_its_dependency_times_two(void)
{
    // Arrange: Given our function dependency returns 100
    // Here we control our test double by injecting a hard-coded return value
    dependency_value_function_fake.return_val = 100;

    // Act: when the function we are testing is called
    uint32_t result = baz();
    
    // Assert: it returns twice the value returned by its dependency
    TEST_ASSERT_EQUAL(200, result);
}
