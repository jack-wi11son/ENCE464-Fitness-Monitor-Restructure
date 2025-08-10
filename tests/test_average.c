#include "unity.h"
#include "average.h"

#define DEFAULT_AVERAGE_BUFFER_SIZE 3
static average_t* avg;

void setUp(void)
{
    // Initialize any necessary resources for the average tests
    avg = CreateAverage(DEFAULT_AVERAGE_BUFFER_SIZE);
}

void tearDown(void)
{
    // Clean up any resources allocated in setUp
}

void test_average_with_zero_size(void)
{
    // Act 
    int16_t running_avg = AvgRunningAverage(avg);
    // Assert
    TEST_ASSERT_EQUAL_INT16(0, running_avg);
}

void test_average_with_one_size(void)
{
    // Arrange
    AddValueAverage(avg, 5);
    // Act 
    int16_t running_avg = AvgRunningAverage(avg);
    // Assert
    TEST_ASSERT_EQUAL_INT16(5, running_avg);
}

void test_average_with_three_size(void)
{
    // Arrange
    AddValueAverage(avg, 5);
    AddValueAverage(avg, 10);
    AddValueAverage(avg, 15);
    // Act 
    int16_t running_avg = AvgRunningAverage(avg);
    // Assert
    TEST_ASSERT_EQUAL_INT16(10, running_avg);
}

void test_average_with_four_size(void)
{
    // Arrange
    AddValueAverage(avg, 5);
    AddValueAverage(avg, 10);
    AddValueAverage(avg, 15);
    AddValueAverage(avg, 20);
    // The buffer is full, so the oldest value (5) will be overwritten
    // Act 
    int16_t running_avg = AvgRunningAverage(avg);
    // Assert
    TEST_ASSERT_EQUAL_INT16(15, running_avg);
}

void test_average_with_seven_size(void)
{
    // Arrange
    AddValueAverage(avg, 5);
    AddValueAverage(avg, 10);
    AddValueAverage(avg, 15);
    AddValueAverage(avg, 20);
    AddValueAverage(avg, 25);
    AddValueAverage(avg, 30); 
    AddValueAverage(avg, 35);
    // The buffer is full, so the oldest value (5) will be overwritten
    // Act 
    int16_t running_avg = AvgRunningAverage(avg);
    // Assert
    TEST_ASSERT_EQUAL_INT16(30, running_avg);
}

void test_average_with_multiple_buffers(void)
{
    // Arrange
    average_t* avg2 = CreateAverage(DEFAULT_AVERAGE_BUFFER_SIZE);
    AddValueAverage(avg, 5);
    AddValueAverage(avg, 10);
    AddValueAverage(avg, 15);
    AddValueAverage(avg2, 100);
    AddValueAverage(avg2, 200);
    AddValueAverage(avg2, 300);

    // The buffer is full, so the oldest value (5) will be overwritten
    // Act 
    int16_t running_avg = AvgRunningAverage(avg);
    int16_t running_avg2 = AvgRunningAverage(avg2);
    // Assert
    TEST_ASSERT_EQUAL_INT16(10, running_avg);
    TEST_ASSERT_EQUAL_INT16(200, running_avg2);
}

void test_FreeAverage(void)
{
    // Act
    FreeAverage(avg);
    // Assert
    //TEST_ASSERT_NULL(avg);
}

void test_average_initialisation(void)
{
    // Assert that the pointer is not NULL
    TEST_ASSERT_NOT_NULL(avg);
}

