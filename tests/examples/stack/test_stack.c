#include "unity.h"

#include "stack.h"

#define DEFAULT_STACK_SIZE_LIMIT 10

stack_t* stack;

void setUp(void)
{
    stack = stack_create(DEFAULT_STACK_SIZE_LIMIT);
}

void tearDown(void)
{
    
}


void test_when_stack_created_then_size_is_zero (void)
{
    // Arrange
    

    // Act
    

    // Assert
    TEST_ASSERT_EQUAL(0, stack_get_size(stack));

}