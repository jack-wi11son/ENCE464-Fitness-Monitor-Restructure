#include "unity.h"
#include "average.h"

#define DEFAULT_AVERAGE_BUFFER_SIZE 3
static average_t* avg;

void setUp(void)
{
    // Initialize any necessary resources for the average tests
    avg = average_create(DEFAULT_AVERAGE_BUFFER_SIZE);
}

void tearDown(void)
{
    // Clean up any resources allocated in setUp
}

void test_average_with_zero_size(void)
{
    // Act 
    int16_t running_avg = average_running_avg(avg);
    // Assert
    TEST_ASSERT_EQUAL_INT16(0, running_avg);
}

void test_average_with_one_size(void)
{
    // Arrange
    average_add_value(avg, 5);
    // Act 
    int16_t running_avg = average_running_avg(avg);
    // Assert
    TEST_ASSERT_EQUAL_INT16(5, running_avg);
}

void test_average_with_three_size(void)
{
    // Arrange
    average_add_value(avg, 5);
    average_add_value(avg, 10);
    average_add_value(avg, 15);
    // Act 
    int16_t running_avg = average_running_avg(avg);
    // Assert
    TEST_ASSERT_EQUAL_INT16(10, running_avg);
}

void test_average_with_four_size(void)
{
    // Arrange
    average_add_value(avg, 5);
    average_add_value(avg, 10);
    average_add_value(avg, 15);
    average_add_value(avg, 20);
    // The buffer is full, so the oldest value (5) will be overwritten
    // Act 
    int16_t running_avg = average_running_avg(avg);
    // Assert
    TEST_ASSERT_EQUAL_INT16(15, running_avg);
}

void test_average_with_seven_size(void)
{
    // Arrange
    average_add_value(avg, 5);
    average_add_value(avg, 10);
    average_add_value(avg, 15);
    average_add_value(avg, 20);
    average_add_value(avg, 25);
    average_add_value(avg, 30); 
    average_add_value(avg, 35);
    // The buffer is full, so the oldest value (5) will be overwritten
    // Act 
    int16_t running_avg = average_running_avg(avg);
    // Assert
    TEST_ASSERT_EQUAL_INT16(30, running_avg);
}

void test_average_with_multiple_buffers(void)
{
    // Arrange
    average_t* avg2 = average_create(DEFAULT_AVERAGE_BUFFER_SIZE);
    average_add_value(avg, 5);
    average_add_value(avg, 10);
    average_add_value(avg, 15);
    average_add_value(avg2, 100);
    average_add_value(avg2, 200);
    average_add_value(avg2, 300);

    // The buffer is full, so the oldest value (5) will be overwritten
    // Act 
    int16_t running_avg = average_running_avg(avg);
    int16_t running_avg2 = average_running_avg(avg2);
    // Assert
    TEST_ASSERT_EQUAL_INT16(10, running_avg);
    TEST_ASSERT_EQUAL_INT16(200, running_avg2);
}

void test_average_free(void)
{
    // Act
    average_free(avg);
    // Assert
    //TEST_ASSERT_NULL(avg);
}

void test_average_initialisation(void)
{
    // Assert that the pointer is not NULL
    TEST_ASSERT_NOT_NULL(avg);
}

