add_tiva_executable(fitness-tracker
    accl_manager.c
    new_goal_reader.c
    input_manager.c
    buttons4.c
    display_manager.c
    i2c_driver.c
    uart_hal_tiva.c
    step_counter_main.c
    switches.c
    average.c
    adc_hal_tiva.c
    device_state.c
    command_manager.c
    serial_manager.c
    input_commands.c
    get_response.c
)
target_compile_options(fitness-tracker PRIVATE -Wall)
target_link_libraries(fitness-tracker PRIVATE tivaware OrbitOLED freertos::heap-4 m)
add_program_target(fitness-tracker PROGRAM_TARGET program DEBUG_TARGET debug)
