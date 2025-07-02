cmake_minimum_required(VERSION 3.16 FATAL_ERROR)
project(FitnessTrackerTests LANGUAGES C)

enable_testing()
add_subdirectory(unity)

add_compile_definitions(UNIT_TEST)

set(SRC_DIR ../target/src)

add_unity_test(test_example examples/test_example.c)
add_unity_test(test_fff examples/test_fff.c)

# circular buffer test example
set(CIRCULAR_BUFFER_DIR examples/circular_buffer)
add_unity_test(test_circular_buffer ${CIRCULAR_BUFFER_DIR}/test_circular_buffer.c ${CIRCULAR_BUFFER_DIR}/circBufT.c)
target_include_directories(test_circular_buffer PRIVATE ${CIRCULAR_BUFFER_DIR})

# stack test example
set(STACK_DIR examples/stack)
add_unity_test(test_stack ${STACK_DIR}/test_stack.c ${STACK_DIR}/stack.c) 
target_include_directories(test_stack PRIVATE ${STACK_DIR})

# Average module (uncomment below when using)
# add_unity_test(test_average test_average.c ${SRC_DIR}/average.c)
# target_include_directories(test_average PRIVATE ${SRC_DIR})