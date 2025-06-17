#include "unity.h"
#include "circBufT.h"

const uint8_t STANDARD_TEST_CAPACITY = 5;
const uint8_t MAX_CAPACITY = UINT8_MAX;
static circBuf buff;

void setUp(void)
{
    buff = initCircBuf(STANDARD_TEST_CAPACITY);
}

void tearDown(void)
{
    freeCircBuf(buff);
}

/* Helper functions */
void writeConsecutiveSequenceToBuffer(uint16_t start, uint16_t size)
{
    for (uint16_t i = 0; i < size; i++) {
      writeCircBuf(buff, start + i);
    }
} 

void assertReadingSequence(uint16_t start, uint16_t size)
{
    for (uint16_t i = 0; i < size; i++) {
      TEST_ASSERT_EQUAL(start + i, readCircBuf(buff));
    }
} 

void completeFullBufferWriteReadCycle(uint16_t size)
{
    for (uint16_t i = 0; i < size; i++)
    {
      writeCircBuf(buff, 20 + i);
      (void)readCircBuf(buff);
    }
}

void reconstructBufferWithSize(uint16_t size)
{
    freeCircBuf(buff);
    buff = initCircBuf(size);
}

/* Test cases */

void test_when_buffer_is_created_then_buffer_empty(void)
{
    // Assert
    TEST_ASSERT_EQUAL(0, readCircBuf(buff));
}

void test_when_single_element_written_to_buffer_then_same_value_is_read(void)
{
    // Act
    writeCircBuf(buff, 11);

    // Assert
    TEST_ASSERT_EQUAL(11, readCircBuf(buff));
}

void test_first_element_in_first_element_out(void)
{
    // Act
    writeConsecutiveSequenceToBuffer(20, STANDARD_TEST_CAPACITY);

    // Assert
    assertReadingSequence(20, STANDARD_TEST_CAPACITY);
}

void test_write_and_read_indices_are_independent(void)
{
    for (uint8_t i = 0; i < STANDARD_TEST_CAPACITY; i++)
    {
      // Act: write one element
      writeCircBuf(buff, 20 + i);

      // Assert: read latest element
      TEST_ASSERT_EQUAL(20 + i, readCircBuf(buff));
    }
}

void test_buffer_is_clean_after_full_buffer_cycle_completed(void)
{
    // Arange
    completeFullBufferWriteReadCycle(STANDARD_TEST_CAPACITY);

    // Assert: same behaviour as when buffer was empty
    TEST_ASSERT_EQUAL(0, readCircBuf(buff));
}

void test_buffer_is_circular(void)
{
    // Arange
    completeFullBufferWriteReadCycle(STANDARD_TEST_CAPACITY);

    // Act
    writeCircBuf(buff, 94);
    writeCircBuf(buff, 95);

    // Assert
    TEST_ASSERT_EQUAL(94, readCircBuf(buff));
    TEST_ASSERT_EQUAL(95, readCircBuf(buff));
}

void test_no_values_overwritten_after_full(void)
{
    // Arrange
    writeConsecutiveSequenceToBuffer(20, STANDARD_TEST_CAPACITY);

    // Act: attempt to write one more element
    writeCircBuf(buff, 87);

    // Assert: first element in, first element out, ignore overflow
    assertReadingSequence(20, STANDARD_TEST_CAPACITY);
}

/* Integration test cases */

void test_min_capacity_when_buffer_is_created_then_buffer_empty(void)
{
    // Arrange
    reconstructBufferWithSize(1);

    // Assert
    TEST_ASSERT_EQUAL(0, readCircBuf(buff));
}

void test_min_capacity_when_single_element_written_to_buffer_then_same_value_is_read(void)
{
    // Arrange
    reconstructBufferWithSize(1);

    // Act
    writeCircBuf(buff, 87);

    // Assert
    TEST_ASSERT_EQUAL(87, readCircBuf(buff));
}

void test_max_capacity_first_element_in_first_element_out (void)
{
    // Arrange
    reconstructBufferWithSize(MAX_CAPACITY);

    // Act
    writeConsecutiveSequenceToBuffer(20, MAX_CAPACITY);

    // Assert
    assertReadingSequence(20, MAX_CAPACITY);
}

void test_capacity_0_invalid(void)
{
    // Arrange
    reconstructBufferWithSize(0);

    // Assert
    TEST_ASSERT_EQUAL(NULL, buff);
}

void test_capacity_higher_than_max_invalid(void)
{
    // Arrange
    reconstructBufferWithSize(MAX_CAPACITY+1);

    // Assert
    TEST_ASSERT_EQUAL(NULL, buff);
}
