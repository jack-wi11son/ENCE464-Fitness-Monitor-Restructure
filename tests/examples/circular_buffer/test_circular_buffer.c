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

void test_new_buffer_is_empty(void)
{
    // Arrange: given buffer is empty

    // Act: when buffer is read
    int32_t value = readCircBuf(buff);

    // Assert
    TEST_ASSERT_EQUAL(0, value);
}

void test_single_element_in_single_element_out(void)
{
    // Arrange: given buffer has a single element
    writeCircBuf(buff, 11);

    // Act: when buffer is read
    int32_t value = readCircBuf(buff);

    // Assert: then the same value is returned
    TEST_ASSERT_EQUAL(11, value);
}

void test_first_element_in_first_element_out(void)
{
    // Arrange: given values are written order
    writeConsecutiveSequenceToBuffer(20, STANDARD_TEST_CAPACITY);

    // Act/Assert: when read, then values are returned in same order
    assertReadingSequence(20, STANDARD_TEST_CAPACITY);
}

void test_write_and_read_indices_are_independent(void)
{
    for (uint8_t i = 0; i < STANDARD_TEST_CAPACITY; i++)
    {
      // Arrange: given one element is written
      writeCircBuf(buff, 20 + i);

      // Act: when buffer is read
      int32_t value = readCircBuf(buff);

      // Assert: the last written element is returned
      TEST_ASSERT_EQUAL(20 + i, value);
    }
}

void test_buffer_is_clean_after_full_buffer_cycle_completed(void)
{
    // Arange
    completeFullBufferWriteReadCycle(STANDARD_TEST_CAPACITY);

    // Act: when buffer is read
    int32_t value = readCircBuf(buff);

    // Assert: same behaviour as when buffer was empty
    TEST_ASSERT_EQUAL(0, value);
}

void test_buffer_is_circular(void)
{
    // Arange: given buffer is fully written to and then fully read from
    completeFullBufferWriteReadCycle(STANDARD_TEST_CAPACITY);

    // Arrange: given a new value is written
    writeCircBuf(buff, 94);

    // Act: when buffer is read
    int32_t value = readCircBuf(buff);

    // Assert: the last written element is returned
    TEST_ASSERT_EQUAL(94, value);
}

void test_no_values_overwritten_after_full(void)
{
    // Arrange: given buffer is filled to capacity
    writeConsecutiveSequenceToBuffer(20, STANDARD_TEST_CAPACITY);

    // Act: when one more element is written to buffer
    writeCircBuf(buff, 87);

    // Assert: first element in, first element out, ignore overflow
    assertReadingSequence(20, STANDARD_TEST_CAPACITY);
}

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
    //TEST_IGNORE();
    
    // Arrange
    reconstructBufferWithSize(MAX_CAPACITY+1);

    // Assert
    TEST_ASSERT_EQUAL(NULL, buff);
}
