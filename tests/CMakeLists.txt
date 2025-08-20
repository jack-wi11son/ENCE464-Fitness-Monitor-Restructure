cmake_minimum_required(VERSION 3.16 FATAL_ERROR)
project(FitnessTrackerTests LANGUAGES C)

include(CTest)
enable_testing()

add_subdirectory(unity)

add_compile_definitions(UNIT_TEST)

set(SRC_DIR ../target/src)
set(MOCKS_DIR mocks)
set(TIVAWARE_DIR ../target/libs/tivaware)
set(UTILS_DIR ../target/libs/tivaware/utils)
set(LIBS_DIR ../target/libs)
set(TARGET_DIR ../target)
set(FREERTOS_PORTABLE_DIR ../target/libs/freertos/portable/GCC/ARM_CM4F)
set(FREERTOS_INCLUDE_DIR ../target/libs/freertos/include)

set(HAL_DIR ${SRC_DIR}/HAL)
set(MODULES_DIR ${SRC_DIR}/modules)
set(MANAGERS_DIR ${SRC_DIR}/managers)

add_unity_test(test_example examples/test_example.c)

# test double example
set(TEST_DOUBLES_DIR examples/test_doubles)
add_unity_test(test_doubles_example 
    ${TEST_DOUBLES_DIR}/test_unit.c 
    ${TEST_DOUBLES_DIR}/unit.c 
    ${TEST_DOUBLES_DIR}/dependency_mock.c)
target_include_directories(test_doubles_example PRIVATE ${TEST_DOUBLES_DIR})

# circular buffer test example
set(CIRCULAR_BUFFER_DIR examples/circular_buffer)
add_unity_test(test_circular_buffer 
    ${CIRCULAR_BUFFER_DIR}/test_circular_buffer.c 
    ${CIRCULAR_BUFFER_DIR}/circBufT.c)
target_include_directories(test_circular_buffer PRIVATE ${CIRCULAR_BUFFER_DIR})

# stack test example
set(STACK_DIR examples/stack)
add_unity_test(test_stack 
    ${STACK_DIR}/test_stack.c 
    ${STACK_DIR}/stack.c) 
target_include_directories(test_stack PRIVATE ${STACK_DIR})

# Average module (uncomment below when using)
add_unity_test(test_average 
   test_average.c 
   ${SRC_DIR}/modules/average.c)
target_include_directories(test_average PRIVATE 
    ${SRC_DIR}
    ${MODULES_DIR}
)

# adc_read module (uncomment below when using)
add_unity_test(test_new_goal_reader 
    test_new_goal_reader.c
    ${SRC_DIR}/modules/new_goal_reader.c
    ${SRC_DIR}/HAL/adc_hal_tiva.c
    ${MOCKS_DIR}/tiva_mocks/adc_mock.c
    ${MOCKS_DIR}/FreeRTOS_mock.c
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/average_mock.c
    ${LIBS_DIR}/freertos/include/FreeRTOS.h
    ${LIBS_DIR}/freertos/include/semphr.h
    ${LIBS_DIR}/freertos/include/queue.h
)

target_include_directories(test_new_goal_reader PRIVATE 
    ${SRC_DIR} 
    ${HAL_DIR} 
    ${MODULES_DIR} 
    ${MANAGERS_DIR} 
    ${MOCKS_DIR} 
    ${LIBS_DIR} 
    ${TIVAWARE_DIR} 
    ${TARGET_DIR} 
    ${FREERTOS_PORTABLE_DIR} 
    ${FREERTOS_INCLUDE_DIR} 
    ${UTILS_DIR}
)


# Command manager test
add_unity_test(test_command_manager 
    test_command_manager.c
    ${SRC_DIR}/managers/command_manager.c
    ${SRC_DIR}/modules/get_response.c
    ${SRC_DIR}/managers/serial_manager.c
    ${UTILS_DIR}/ustdlib.c
    ${MOCKS_DIR}/FreeRTOS_mock.c
    ${LIBS_DIR}/freertos/include/FreeRTOS.h
    ${LIBS_DIR}/freertos/include/queue.h
    ${LIBS_DIR}/freertos/include/task.h
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/display_manager_mock.c
    ${MOCKS_DIR}/serial_hal_mock.c
)
target_include_directories(test_command_manager PRIVATE 
    ${SRC_DIR} 
    ${HAL_DIR} 
    ${MODULES_DIR} 
    ${MANAGERS_DIR} 
    ${MOCKS_DIR} 
    ${LIBS_DIR} 
    ${TIVAWARE_DIR} 
    ${TARGET_DIR} 
    ${FREERTOS_PORTABLE_DIR} 
    ${FREERTOS_INCLUDE_DIR} 
    ${UTILS_DIR}
)


# Serial manager test
add_unity_test(test_serial_manager 
    test_serial_manager.c
    ${SRC_DIR}/managers/serial_manager.c
    ${UTILS_DIR}/ustdlib.c
    ${MOCKS_DIR}/FreeRTOS_mock.c
    ${LIBS_DIR}/freertos/include/FreeRTOS.h
    ${LIBS_DIR}/freertos/include/task.h
    ${MOCKS_DIR}/tiva_mocks/sysctl_mock.c
    ${MOCKS_DIR}/serial_hal_mock.c
    ${MOCKS_DIR}/command_manager_mock.c
)

target_include_directories(test_serial_manager PRIVATE 
    ${SRC_DIR} 
    ${HAL_DIR} 
    ${MODULES_DIR} 
    ${MANAGERS_DIR} 
    ${MOCKS_DIR} 
    ${LIBS_DIR} 
    ${TIVAWARE_DIR} 
    ${TARGET_DIR} 
    ${FREERTOS_PORTABLE_DIR} 
    ${FREERTOS_INCLUDE_DIR} 
    ${UTILS_DIR}
)
