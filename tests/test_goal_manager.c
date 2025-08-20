#include "unity.h"
#include "goal_manager.h"

#include "fff.h"
DEFINE_FFF_GLOBALS;

#include "tiva_mocks/adc_mock.h"
#include "tiva_mocks/sysctl_mock.h"
#include "average_mock.h"
#include "FreeRTOS_mock.h"
//#include "device_state_mock.h"

#define FAKE_ADC_VALUE 0xADC // MAX 12 bit for the adc input

/* Helper functions */      
void reset_fff(void)
{
    FFF_ADC_FAKES_LIST(RESET_FAKE);
    FFF_SYSCTL_FAKES_LIST(RESET_FAKE);
    FFF_AVERAGE_FAKES_LIST(RESET_FAKE);
    FFF_RTOS_FAKES_LIST(RESET_FAKE);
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
int32_t ADCSequenceDataGet_fake_adc_value(uint32_t arg0, uint32_t arg1,
                                  uint32_t *arg2)
{
    (void)arg0;
    (void)arg1;
    *arg2 = FAKE_ADC_VALUE;
    return 0;
}

/* Unity setup and teardown */
void setUp(void)
{
    reset_fff();
}

void tearDown(void)
{
    
}

/* Test cases - Initgoal */
void test_goal_init_enables_adc(void)
{
    // Act
    InitGoal();

    // Assert
    TEST_ASSERT_EQUAL(1, SysCtlPeripheralEnable_fake.call_count);
    TEST_ASSERT_EQUAL(SYSCTL_PERIPH_ADC0, SysCtlPeripheralEnable_fake.arg0_val);
}

void test_goal_init_initialises_adc_sequence(void)
{
    // Act
    InitGoal();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceConfigure_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCSequenceConfigure_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCSequenceConfigure_fake.arg1_val);  
    TEST_ASSERT_EQUAL(ADC_TRIGGER_PROCESSOR, ADCSequenceConfigure_fake.arg2_val);
    TEST_ASSERT_EQUAL(0, ADCSequenceConfigure_fake.arg3_val);
}

void test_goal_init_initialises_adc_sequence_step(void)
{
    // Act
    InitGoal();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceStepConfigure_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCSequenceStepConfigure_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCSequenceStepConfigure_fake.arg1_val);  
    TEST_ASSERT_EQUAL(0, ADCSequenceStepConfigure_fake.arg2_val);
    TEST_ASSERT_EQUAL((ADC_CTL_CH0 | ADC_CTL_IE | ADC_CTL_END), ADCSequenceStepConfigure_fake.arg3_val);
}

void test_goal_init_enables_adc_sequence(void)
{
    // Act
    InitGoal();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCSequenceEnable_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCSequenceEnable_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCSequenceEnable_fake.arg1_val);  
}

void test_goal_init_registers_adc_interrupt(void)
{
    // Act
    InitGoal();
    void (*handler_ptr)(void) = ADCIntRegister_fake.arg2_val;

    // Assert
    TEST_ASSERT_EQUAL(1, ADCIntRegister_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCIntRegister_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCIntRegister_fake.arg1_val);  
    TEST_ASSERT_EQUAL(handler_ptr, ADCIntRegister_fake.arg2_val);
}

void test_goal_init_enables_adc_before_other_adc_operations(void)
{
    // Act
    InitGoal();

    // Assert
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCSequenceConfigure);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCSequenceStepConfigure);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCSequenceEnable);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCIntRegister);
    assert_f1_called_before_f2((void*)SysCtlPeripheralEnable, (void*)ADCIntEnable);
}

void test_goal_init_enables_adc_interrupt(void)
{
    // Act
    InitGoal();
    
    // Assert
    TEST_ASSERT_EQUAL(1, ADCIntEnable_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCIntEnable_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCIntEnable_fake.arg1_val);  
}

void test_goal_init_initialises_average(void)
{   
    // Act
    InitGoal();

    // Assert
    // TODO: assert that the average initialisation function is called once
    TEST_ASSERT_EQUAL(1, CreateAverage_fake.call_count);
    // TODO: assert that the first argument passed is the correct buffer size
    TEST_ASSERT_EQUAL(10, CreateAverage_fake.arg0_val);
}

/* Test cases - PollADC */
void test_goal_poll_triggers_adc(void)
{
    // Act
    InitGoal();
    TaskGoal(NULL);
    // Assert
    TEST_ASSERT_EQUAL(1, ADCProcessorTrigger_fake.call_count);
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCProcessorTrigger_fake.arg0_val);
}

/* Test cases - IntHandlerADC */
void test_goal_int_handler_clears_adc_interrupt(void)
{
    // Arrange
    InitGoal();
    void (*handler_ptr)(void) = ADCIntRegister_fake.arg2_val;

    // Act
    handler_ptr();

    // Assert
    TEST_ASSERT_EQUAL(1, ADCIntClear_fake.call_count);
}

void test_goal_int_handler_reads_correct_adc_channel_and_seq(void)
{
    // Arrange
    InitGoal();
    void (*handler_ptr)(void) = ADCIntRegister_fake.arg2_val;

    // Act
    handler_ptr();

    // Assert
    TEST_ASSERT_EQUAL(ADC0_BASE, ADCIntClear_fake.arg0_val);
    TEST_ASSERT_EQUAL(3, ADCIntClear_fake.arg1_val);
}

void test_goal_int_handler_writes_correct_value(void)
{
    // Arrange
    InitGoal();
    void (*handler_ptr)(void) = ADCIntRegister_fake.arg2_val;
    ADCSequenceDataGet_fake.custom_fake = ADCSequenceDataGet_fake_adc_value;

    // Act
    handler_ptr();

    // Assert
    TEST_ASSERT_EQUAL_HEX32(FAKE_ADC_VALUE, *ADCSequenceDataGet_fake.arg2_val);
}

/* Test cases - ReadADC */
void test_goal_ReadADC_with_hal_callback(void)
{
    // Arrange
    InitGoal();
    void (*handler_ptr)(void) = ADCIntRegister_fake.arg2_val;
    ADCSequenceDataGet_fake.custom_fake = ADCSequenceDataGet_fake_adc_value;

    // Simulate the HAL calling the registered callback with a fake ADC value
    handler_ptr();
    TaskGoal(NULL);

    // Act
    uint32_t value = AddValueAverage_fake.arg1_val;

    // Assert
    TEST_ASSERT_EQUAL_HEX16(FAKE_ADC_VALUE, value);
}

void test_goal_uses_correct_average_object(void)
{
    // Arrange
    average_t* test_buffer; // Create a pointer to the average buffer
    CreateAverage_fake.return_val = test_buffer;
    InitGoal();
    TEST_ASSERT_EQUAL(1, CreateAverage_fake.call_count);
    
    reset_fff(); // Reset call history so we only see calls from ReadADC
    TEST_ASSERT_EQUAL(0, CreateAverage_fake.call_count);
    // Act
    TaskGoal(NULL);

    printf("expected_buffer:           %p\n", (void*)test_buffer);
    printf("AddValueAverage_fake:    %p\n", (void*)AddValueAverage_fake.arg0_val);
    printf("AvgRunningAverage_fake:  %p\n", (void*)AvgRunningAverage_fake.arg0_val);

    // Assert
    // Check that AddValueAverage and AvgRunningAverage were called with the correct buffer pointer
    TEST_ASSERT_EQUAL_PTR(test_buffer, AddValueAverage_fake.arg0_val);
    TEST_ASSERT_EQUAL_PTR(test_buffer, AvgRunningAverage_fake.arg0_val);
    //TEST_FAIL();

}
// cooked
// void test_goal_ReadADC_returns_value_from_average_module(void)
// {
//     // Arrange
//     InitGoal();
//     int16_t fake_average = 0x1234;
//     AvgRunningAverage_fake.return_val = fake_average;
//     UpdateGoal();

//     // Act
//     uint32_t value = GetNewGoal();

//     // Assert
//     TEST_ASSERT_EQUAL_HEX32(fake_average, value);
// }