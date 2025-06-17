cmake_minimum_required(VERSION 3.16 FATAL_ERROR)
project(FitnessTrackerTests LANGUAGES C)

enable_testing()
add_subdirectory(unity)

add_unity_test(test_example examples/test_example.c)
add_unity_test(test_fff examples/test_fff.c)

set(CIRCULAR_BUFFER_DIR examples/circular_buffer)
add_unity_test(test_circular_buffer ${CIRCULAR_BUFFER_DIR}/test_circular_buffer.c ${CIRCULAR_BUFFER_DIR}/circBufT.c)
target_include_directories(test_circular_buffer PRIVATE examples/circular_buffer/)
