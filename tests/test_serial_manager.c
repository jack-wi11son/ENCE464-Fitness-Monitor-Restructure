#include "unity.h"
#include "serial_manager.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "string.h"
#include "tiva_mocks/sysctl_mock.h"
#include "FreeRTOS_mock.h"
#include "serial_hal_mock.h"
#include "command_manager_mock.h"

#define COMMAND_QUEUE_LENGTH 5

/* Helper functions */      
void reset_fff(void)
{
    FFF_RTOS_FAKES_LIST(RESET_FAKE);
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_COMMAND_FAKES_LIST(RESET_FAKE);
    FFF_SERIAL_HAL_FAKES_LIST(RESET_FAKE);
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
static char* testReceiveBuffer;
uint32_t ReceiveNonBlockingSerialHal_custom_fake(char *buf, uint32_t len) {
    // Simulate receiving a string
    strncpy(buf, testReceiveBuffer, len);
    return strlen(testReceiveBuffer); // Return length of received string
}


/* Unity setup and teardown */
void setUp(void)
{
    InitSerial();
    reset_fff();
}

void tearDown(void)
{
    
}

// *******************************************************
// Test cases for serial_manager.c
// *******************************************************

// EchoSerial
void test_EchoSerial_should_echo_when_receive_nonempty(void)
{
    // Arrange
    testReceiveBuffer = "test command";
    ReceiveNonBlockingSerialHal_fake.custom_fake = ReceiveNonBlockingSerialHal_custom_fake;
    // Act
    EchoSerial();

    // Assert
    TEST_ASSERT_EQUAL(1, SendBlockingSerialHal_fake.call_count);
    TEST_ASSERT_EQUAL_STRING("test command ", SendBlockingSerialHal_fake.arg0_val);
}

void test_EchoSerial_should_not_echo_when_receive_empty(void)
{
    // Arrange
    ReceiveNonBlockingSerialHal_fake.return_val = 0;

    // Act
    EchoSerial();

    // Assert
    TEST_ASSERT_EQUAL(0, SendBlockingSerialHal_fake.call_count);
}

// InitSerial
void test_InitSerial_should_init_hal_and_create_task(void)
{
    // Arrange
    reset_fff();

    // Act
    InitSerial();

    // Assert
    TEST_ASSERT_EQUAL(1, InitSerialHal_fake.call_count);
}

// TaskSerial
void test_TaskSerial_should_send_prefix_error_when_no_prefix(void)
{
    // Arrange
    testReceiveBuffer = "xxx";
    ReceiveNonBlockingSerialHal_fake.custom_fake = ReceiveNonBlockingSerialHal_custom_fake;
    ReceiveNonBlockingSerialHal_fake.return_val = strlen(testReceiveBuffer);

    SendCommand_fake.return_val = CMD_SUCCESS; // not reached

    // Act
    TaskSerial(NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\":\"error\",\"msg\":\"Command Prefix Error\"}\r\n",
        SendBlockingSerialHal_fake.arg0_history[SendBlockingSerialHal_fake.call_count-1]
    );
}

void test_TaskSerial_should_send_unknown_command_error(void)
{
    // Arrange
    testReceiveBuffer = "fm!badcmd";
    ReceiveNonBlockingSerialHal_fake.custom_fake = ReceiveNonBlockingSerialHal_custom_fake;
    ReceiveNonBlockingSerialHal_fake.return_val = strlen(testReceiveBuffer);

    StringToIDCommand_fake.return_val = false;

    // Act
    TaskSerial(NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\":\"error\",\"msg\":\"Unknown command\"}\r\n",
        SendBlockingSerialHal_fake.arg0_history[SendBlockingSerialHal_fake.call_count-1]
    );
}


void test_TaskSerial_should_send_error_when_param_missing(void)
{
    // Arrange
    testReceiveBuffer = "fm!set!"; // command + empty param
    ReceiveNonBlockingSerialHal_fake.custom_fake = ReceiveNonBlockingSerialHal_custom_fake;
    ReceiveNonBlockingSerialHal_fake.return_val = strlen(testReceiveBuffer);

    StringToIDCommand_fake.return_val = true; // Pretend "set" is valid

    // Act
    TaskSerial(NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\":\"error\",\"msg\":\"Parameter missing\"}\r\n",
        SendBlockingSerialHal_fake.arg0_history[SendBlockingSerialHal_fake.call_count-1]
    );
}

void test_TaskSerial_should_send_ok_on_valid_command_no_param(void)
{
    // Arrange
    testReceiveBuffer = "fm!status";
    ReceiveNonBlockingSerialHal_fake.custom_fake = ReceiveNonBlockingSerialHal_custom_fake;
    ReceiveNonBlockingSerialHal_fake.return_val = strlen(testReceiveBuffer);

    StringToIDCommand_fake.return_val = true;
    SendCommand_fake.return_val = CMD_SUCCESS;

    // Act
    TaskSerial(NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\":\"ok\"}\r\n",
        SendBlockingSerialHal_fake.arg0_history[SendBlockingSerialHal_fake.call_count-1]
    );
}

void test_TaskSerial_should_send_ok_on_valid_command_with_param(void)
{
    // Arrange
    testReceiveBuffer = "fm!set!42";
    ReceiveNonBlockingSerialHal_fake.custom_fake = ReceiveNonBlockingSerialHal_custom_fake;
    ReceiveNonBlockingSerialHal_fake.return_val = strlen(testReceiveBuffer);

    StringToIDCommand_fake.return_val = true;
    SendCommand_fake.return_val = CMD_SUCCESS;

    // Act
    TaskSerial(NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\":\"ok\"}\r\n",
        SendBlockingSerialHal_fake.arg0_history[SendBlockingSerialHal_fake.call_count-1]
    );
}

void test_TaskSerial_should_send_param_required_error(void)
{
    // Arrange
    testReceiveBuffer = "fm!set";
    ReceiveNonBlockingSerialHal_fake.custom_fake = ReceiveNonBlockingSerialHal_custom_fake;
    ReceiveNonBlockingSerialHal_fake.return_val = strlen(testReceiveBuffer);

    StringToIDCommand_fake.return_val = true;
    SendCommand_fake.return_val = CMD_PARAM_ERROR;

    // Act
    TaskSerial(NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\":\"error\",\"msg\":\"Param Required\"}\r\n",
        SendBlockingSerialHal_fake.arg0_history[SendBlockingSerialHal_fake.call_count-1]
    );
}

void test_TaskSerial_should_send_queue_error(void)
{
    // Arrange
    testReceiveBuffer = "fm!set";
    ReceiveNonBlockingSerialHal_fake.custom_fake = ReceiveNonBlockingSerialHal_custom_fake;
    ReceiveNonBlockingSerialHal_fake.return_val = strlen(testReceiveBuffer);

    StringToIDCommand_fake.return_val = true;
    SendCommand_fake.return_val = CMD_QUEUE_ERROR;

    // Act
    TaskSerial(NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\":\"error\",\"msg\":\"Queue Error\"}\r\n",
        SendBlockingSerialHal_fake.arg0_history[SendBlockingSerialHal_fake.call_count-1]
    );
}

void test_TaskSerial_empty_cmd_no_param(void)
{
    // Arrange
    testReceiveBuffer = "fm!";
    ReceiveNonBlockingSerialHal_fake.custom_fake = ReceiveNonBlockingSerialHal_custom_fake;
    ReceiveNonBlockingSerialHal_fake.return_val = strlen(testReceiveBuffer);

    StringToIDCommand_fake.return_val = false;
    SendCommand_fake.return_val = CMD_SUCCESS;

    // Act
    TaskSerial(NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\":\"error\",\"msg\":\"Unknown command\"}\r\n",
        SendBlockingSerialHal_fake.arg0_history[SendBlockingSerialHal_fake.call_count-1]
    );
}

void test_TaskSerial_empty_cmd_with_empty_param(void)
{
    // Arrange
    testReceiveBuffer = "fm!!";
    ReceiveNonBlockingSerialHal_fake.custom_fake = ReceiveNonBlockingSerialHal_custom_fake;
    ReceiveNonBlockingSerialHal_fake.return_val = strlen(testReceiveBuffer);

    StringToIDCommand_fake.return_val = false;
    SendCommand_fake.return_val = CMD_SUCCESS;

    // Act
    TaskSerial(NULL);

    // Assert
    TEST_ASSERT_EQUAL_STRING(
        "{\"status\":\"error\",\"msg\":\"Unknown command\"}\r\n",
        SendBlockingSerialHal_fake.arg0_history[SendBlockingSerialHal_fake.call_count-1]
    );
}