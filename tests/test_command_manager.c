#include "unity.h"
#include "command_manager.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/sysctl_mock.h"
#include "FreeRTOS_mock.h"
#include "display_manager_mock.h"

#define COMMAND_QUEUE_LENGTH 5

/* Helper functions */      
void reset_fff(void)
{
    FFF_RTOS_FAKES_LIST(RESET_FAKE);
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_DISPLAY_FAKES_LIST(RESET_FAKE);
    FFF_RESET_HISTORY();
    // This is required so we don't get stuck in an infinite loop
    SysCtlPeripheralReady_fake.return_val = true;
}

void assert_f1_called_before_f2(void* f1, void* f2)
{
    int8_t i_f1 = -1;
    int8_t i_f2 = -1;

    for (uint8_t i = 0; i < FFF_CALL_HISTORY_LEN; i++)
    {
        if(fff.call_history[i] == NULL)
            break;

        if (i_f1 == -1 && fff.call_history[i] == f1) i_f1 = i;
        if (i_f2 == -1 && fff.call_history[i] == f2) i_f2 = i;        
    }
    
    TEST_ASSERT(i_f1 < i_f2);
}

/* Custom fakes */
BaseType_t xQueueReceive_custom_fake(QueueHandle_t queue, void* cmd, TickType_t ticks) {
    command_t testCommand = { .ID = CMD_NEXT_SCREEN, .param = 42 };
    *(command_t*)cmd = testCommand; // Simulate receiving the test command
    return pdPASS;
}

static command_t lastSentCommand;
BaseType_t xQueueSend_custom_fake(QueueHandle_t queue, const void* cmd, TickType_t ticks) {
    // Copy the struct being sent so it survives after SendCommand returns
    memcpy(&lastSentCommand, cmd, sizeof(command_t));
    // Simulate successful send
    return pdPASS;
}

BaseType_t xQueueSend_custom_fake_full(QueueHandle_t queue, const void* cmd, TickType_t ticks) {
    // Copy the struct being sent so it survives after SendCommand returns
    memcpy(&lastSentCommand, cmd, sizeof(command_t));
    // Simulate successful send
    return errQUEUE_FULL;
}

/* Unity setup and teardown */
void setUp(void)
{
    xQueueCreate_fake.return_val = (QueueHandle_t)0x1234; // Simulate a valid queue handle
    InitCommand();
    reset_fff();
}

void tearDown(void)
{
    
}

// *******************************************************
// Test cases for command_manager.c
// *******************************************************

// *******************************************************
// Test cases for InitCommand function
// *******************************************************
void test_InitCommand_creates_queue(void)
{
    // Arrange
    xQueueCreate_fake.return_val = (QueueHandle_t)0x1234; // Simulate a valid queue handle

    // Act
    InitCommand();

    // Assert
    TEST_ASSERT_EQUAL(1, xQueueCreate_fake.call_count); // Ensure xQueueCreate was called
    TEST_ASSERT_EQUAL(COMMAND_QUEUE_LENGTH, xQueueCreate_fake.arg0_val); // Check queue length
    TEST_ASSERT_EQUAL(sizeof(command_t), xQueueCreate_fake.arg1_val);    // Check item size
    TEST_ASSERT_EQUAL_PTR((QueueHandle_t)0x1234, GetCommandQueue());     // Verify queue handle
}

void test_InitCommand_creates_task(void)
{
    // Arrange
    xTaskCreate_fake.return_val = pdPASS; // Simulate successful task creation

    // Act
    InitCommand();

    // Assert
    TEST_ASSERT_EQUAL(1, xTaskCreate_fake.call_count); // Ensure xTaskCreate was called
    TEST_ASSERT_EQUAL_PTR(TaskCommand, xTaskCreate_fake.arg0_val); // Check task function
    TEST_ASSERT_EQUAL_STRING("Command_Task", xTaskCreate_fake.arg1_val); // Check task name
    TEST_ASSERT_EQUAL(configMINIMAL_STACK_SIZE, xTaskCreate_fake.arg2_val); // Check stack size
    TEST_ASSERT_EQUAL(NULL, xTaskCreate_fake.arg3_val); // Check parameters
    TEST_ASSERT_EQUAL(tskIDLE_PRIORITY + 1, xTaskCreate_fake.arg4_val); // Check priority
    TEST_ASSERT_EQUAL(NULL, xTaskCreate_fake.arg5_val); // Check task handle
}

void test_InitCommand_initializes_queue_and_task(void)
{
    // Arrange
    xQueueCreate_fake.return_val = (QueueHandle_t)0x1234; // Simulate a valid queue handle
    xTaskCreate_fake.return_val = pdPASS;                // Simulate successful task creation

    // Act
    InitCommand();

    // Assert
    TEST_ASSERT_EQUAL_PTR((QueueHandle_t)0x1234, GetCommandQueue()); // Verify queue handle
    TEST_ASSERT_EQUAL(1, xQueueCreate_fake.call_count);             // Ensure queue was created
    TEST_ASSERT_EQUAL(1, xTaskCreate_fake.call_count);              // Ensure task was created
}

void test_InitCommand_handles_task_creation_failure(void)
{
    // Arrange
    xQueueCreate_fake.return_val = (QueueHandle_t)0x1234; // Simulate a valid queue handle
    xTaskCreate_fake.return_val = pdFAIL;                // Simulate task creation failure

    // Act
    InitCommand();

    // Assert
    TEST_ASSERT_EQUAL(1, xQueueCreate_fake.call_count); // Ensure queue was created
    TEST_ASSERT_EQUAL(1, xTaskCreate_fake.call_count);  // Ensure task creation was attempted
    // Optionally, check for error handling behavior (e.g., logging or retries)
}


// *******************************************************
// Test cases for SendCommand function
// *******************************************************
void test_SendCommand_sends_command_to_queue(void)
{
    // Arrange
    command_t testCommand = { .ID = CMD_NEXT_SCREEN, .param = 3 };
    xQueueSend_fake.return_val = pdPASS; // Simulate successful queue send
    xQueueSend_fake.custom_fake = xQueueSend_custom_fake; // Use custom fake to simulate command send

    // Act
    commandStatus_t Response = SendCommand(testCommand);

    // Assert
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count); // Ensure xQueueSend was called once
    TEST_ASSERT_EQUAL_PTR(GetCommandQueue(), xQueueSend_fake.arg0_val); // Check queue handle
    TEST_ASSERT_EQUAL_MEMORY(&testCommand, &lastSentCommand, sizeof(command_t)); // Check if the command was sent correctly
    TEST_ASSERT_EQUAL(0, xQueueSend_fake.arg2_val);                    // Check timeout
    TEST_ASSERT_EQUAL(Response, CMD_SUCCESS); // Ensure response indicates success
}

void test_SendCommand_handles_null_queue(void)
{
    // Arrange
    ResetCommandQueue(); // Set commandQueue to NULL
    command_t testCommand = { .ID = CMD_NEXT_SCREEN, .param = 42 };

    // Act
    commandStatus_t Response = SendCommand(testCommand);

    // Assert
    TEST_ASSERT_EQUAL(0, xQueueSend_fake.call_count); // Ensure xQueueSend was not called
    TEST_ASSERT_EQUAL(Response, CMD_QUEUE_ERROR); // Ensure response indicates queue error
}

void test_SendCommand_handles_full_queue(void)
{
    // Arrange
    command_t testCommand = { .ID = CMD_PREV_SCREEN, .param = 32 };
    xQueueSend_fake.custom_fake = xQueueSend_custom_fake_full; // Use custom fake to simulate command send
    xQueueSend_fake.return_val = errQUEUE_FULL; // Simulate a full queue

    // Act
    commandStatus_t Response = SendCommand(testCommand);

    // Assert
    TEST_ASSERT_EQUAL(1, xQueueSend_fake.call_count); // Ensure xQueueSend was called
    TEST_ASSERT_EQUAL_PTR(GetCommandQueue(), xQueueSend_fake.arg0_val); // Check queue handle
    TEST_ASSERT_EQUAL_MEMORY(&testCommand, &lastSentCommand, sizeof(command_t)); // Check if the command was sent correctly
    TEST_ASSERT_EQUAL(0, xQueueSend_fake.arg2_val);                    // Check timeout
    TEST_ASSERT_EQUAL(CMD_QUEUE_FULL, Response); // Ensure response indicates queue full
}

void test_TaskCommand_handles_null_queue(void)
{
    // Arrange
    ResetCommandQueue(); // Set commandQueue to NULL

    // Act
    TaskCommand(NULL); // Call the task function directly

    // Assert
    TEST_ASSERT_EQUAL(0, xQueueReceive_fake.call_count); // Ensure xQueueSend was not called
}

void test_TaskCommand_processes_commands(void)
{
    // Arrange
    xQueueReceive_fake.custom_fake = xQueueReceive_custom_fake; // Use custom fake to simulate command reception

    // Act
    TaskCommand(NULL); // Call the task function directly

    // Assert
    TEST_ASSERT_EQUAL(1, xQueueReceive_fake.call_count); // Ensure xQueueReceive was called
    TEST_ASSERT_EQUAL(1, NextScreenDisplay_fake.call_count); // Ensure NextScreenDisplay was called
}

// void test_InitCommand_handles_queue_creation_failure(void)
// {
//     // Arrange
//     xQueueCreate_fake.return_val = NULL; // Simulate queue creation failure

//     // Act
//     InitCommand();

//     // Assert
//     TEST_ASSERT_EQUAL(1, xQueueCreate_fake.call_count); // Ensure xQueueCreate was called
//     TEST_ASSERT_EQUAL(NULL, GetCommandQueue());        // Ensure queue handle is NULL
//     TEST_ASSERT_EQUAL(0, xTaskCreate_fake.call_count); // Ensure task was not created
// }

// void test_InitCommand_handles_task_creation_failure(void)
// {
//     // Arrange
//     xQueueCreate_fake.return_val = (QueueHandle_t)0x1234; // Simulate successful queue creation
//     xTaskCreate_fake.return_val = pdFAIL;                // Simulate task creation failure

//     // Act
//     InitCommand();

//     // Assert
//     TEST_ASSERT_EQUAL(1, xQueueCreate_fake.call_count); // Ensure queue was created
//     TEST_ASSERT_EQUAL(1, xTaskCreate_fake.call_count);  // Ensure task creation was attempted
//     TEST_ASSERT_EQUAL_PTR((QueueHandle_t)0x1234, GetCommandQueue()); // Verify queue handle
// }