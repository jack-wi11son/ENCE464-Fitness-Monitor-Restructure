#ifndef RTOS_MOCK_H_
#define RTOS_MOCK_H_

#include "fff.h"
#include "..\target\libs\freertos\include\FreeRTOS.h"
#include "..\target\libs\freertos\include\queue.h"


// #ifndef TickType_t
// #define TickType_t uint32_t
// #endif

#undef xQueueCreate
#undef xQueueSend 
#undef vTaskDelayUntil

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_COMMAND_FAKES_LIST(FUNC) \
    FUNC(xQueueSend)               \
    FUNC(xQueueReceive)          \
    FUNC(xQueueCreate)                \
    FUNC(xTaskCreate)                \
    FUNC(vTaskDelay)               \
    FUNC(vTaskStartScheduler)          \
    FUNC(vTaskDelayUntil)                

// Queue mocks
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xQueueSend, QueueHandle_t, const void*, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xQueueReceive, QueueHandle_t, void*, TickType_t);
DECLARE_FAKE_VALUE_FUNC(QueueHandle_t, xQueueCreate, UBaseType_t, UBaseType_t);

// Task mocks
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xTaskCreate, TaskFunction_t, const char*, uint16_t, void*, UBaseType_t, TaskHandle_t*);
DECLARE_FAKE_VOID_FUNC(vTaskDelay, TickType_t);
DECLARE_FAKE_VOID_FUNC(vTaskStartScheduler);
DECLARE_FAKE_VOID_FUNC(vTaskDelayUntil, TickType_t*, TickType_t);

// TickType_t test_tick;
// TickType_t* test_tick_ptr;

#endif // RTOS_MOCK_H_