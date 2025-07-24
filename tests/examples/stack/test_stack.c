#include "unity.h"

#include "stack.h"

#define DEFAULT_STACK_SIZE_LIMIT 10

static stack_t* stack;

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

void test_pushed_once_then_size_is_one(void)
{
    // Arrange
    

    // Act
    stack_push(stack, 7);

    // Assert
    TEST_ASSERT_EQUAL(1, stack_get_size(stack));
}