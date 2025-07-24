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

void test_pop_when_stack_empty (void)
{
    // Arrange
    

    // Act
    uint32_t value = stack_pop(stack);

    // Assert
    TEST_ASSERT_EQUAL(0, value);
}

void test_pushed_once_then_size_is_one(void)
{
    // Arrange
    

    // Act
    stack_push(stack, 7);

    // Assert
    TEST_ASSERT_EQUAL(1, stack_get_size(stack));
}

void test_pushed_once_then_pop(void)
{
    // Arrange
    

    // Act
    stack_push(stack, 7);
    uint32_t value = stack_pop(stack);

    // Assert
    TEST_ASSERT_EQUAL(7, value);
}

void test_pushed_once_then_pop_size_is_zero(void)
{
    // Arrange
    

    // Act
    stack_push(stack, 9);
    uint32_t value = stack_pop(stack);

    // Assert
    TEST_ASSERT_EQUAL(0, stack_get_size(stack));
}

void test_pushed_three_times_size_is_three(void)
{
    // Arrange
    

    // Act
    stack_push(stack, 9);
    stack_push(stack, 8);
    stack_push(stack, 7);

    // Assert
    TEST_ASSERT_EQUAL(3, stack_get_size(stack));
}

void test_push_then_pop_order(void)
{
    // Arrange
    uint32_t* expected_values = (uint32_t[]){10, 6, 3};
    uint32_t* actual_values = (uint32_t[]){0, 0, 0};

    // Act
    stack_push(stack, 3);
    stack_push(stack, 6);
    stack_push(stack, 10);

    actual_values[0] = stack_pop(stack);
    actual_values[1] = stack_pop(stack);
    actual_values[2] = stack_pop(stack);

    // Assert
    TEST_ASSERT_EQUAL_UINT32_ARRAY(expected_values, actual_values, 3);
}

void test_independant_stacks(void)
{
    // Arrange
    stack_t* stack2 = stack_create(DEFAULT_STACK_SIZE_LIMIT);


    // Act
    stack_push(stack, 3);
    stack_push(stack2, 6);

    uint32_t value1 = stack_pop(stack);
    uint32_t value2 = stack_pop(stack2);

    // Assert
    TEST_ASSERT_EQUAL(3, value1);
    TEST_ASSERT_EQUAL(6, value2);
}