add_tiva_executable(fitness-tracker
    step_counter_main.c
    drivers/i2c_driver.c
    HAL/buttons4_hal_tiva.c
    HAL/uart_hal_tiva.c
    HAL/switches_hal_tiva.c
    HAL/adc_hal_tiva.c
    HAL/error_blink_hal_tiva.c
    
    managers/command_manager.c
    managers/serial_manager.c
    managers/input_manager.c
    managers/display_manager.c
    managers/goal_manager.c
    managers/step_manager.c
    modules/input_commands.c
    modules/average.c
    modules/get_response.c

    accl_manager.c
    device_state.c
    
)

target_include_directories(fitness-tracker PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/drivers
    ${CMAKE_CURRENT_SOURCE_DIR}/HAL
    ${CMAKE_CURRENT_SOURCE_DIR}/managers
    ${CMAKE_CURRENT_SOURCE_DIR}/modules
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_compile_options(fitness-tracker PRIVATE -Wall)
target_link_libraries(fitness-tracker PRIVATE tivaware OrbitOLED freertos::heap-4 m)
add_program_target(fitness-tracker PROGRAM_TARGET program DEBUG_TARGET debug)
