#include <stdio.h>

#include "fff.h"
#include "unity.h"

#include "unit.h"
#include "dependency_mock.h"

DEFINE_FFF_GLOBALS;

/**** Unity setup/teardown ****
* We need to reset the state of the test doubles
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
    TEST_ASSERT_EQUAL_STRING("123456789", dependency_arg_function_fake.arg0_val);
    TEST_ASSERT_EQUAL(9, dependency_arg_function_fake.arg1_val);
}

void test_baz_returns_the_return_value_of_its_dependency_times_two(void)
{
    // Here we control our test double by injecting a hard-coded return value.
    // Notice that that the behaviour we specify is completely independent
    // from the actual behavior in dependency.c, thus isolating the dependency.

    // Arrange: Given our function dependency returns 100
    dependency_value_function_fake.return_val = 100;

    // Act: when the function we are testing is called
    uint32_t result = baz();
    
    // Assert: it returns twice the value returned by its dependency
    TEST_ASSERT_EQUAL(200, result);
}
