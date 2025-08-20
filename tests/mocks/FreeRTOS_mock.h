#ifndef RTOS_MOCK_H_
#define RTOS_MOCK_H_

#include "fff.h"
#include "../target/libs/freertos/include/FreeRTOS.h"
#include "../target/libs/freertos/include/queue.h"
#include "../target/libs/freertos/include/semphr.h"


// #ifndef TickType_t
// #define TickType_t uint32_t
// #endif

#undef xQueueCreate
#undef xQueueSend 
#undef vTaskDelayUntil

#undef xSemaphoreTake
#undef xSemaphoreGive
#undef xSemaphoreCreateMutex

/**
 * This is a macro that allows us to perform
 * an operation on all the functions declared
 * in this mock at once for shorthand. The most
 * obvious use for this is reseting the fake 
 * objects all together in the setUp function.
 */
#define FFF_RTOS_FAKES_LIST(FUNC) \
    FUNC(xQueueSend)               \
    FUNC(xQueueReceive)          \
    FUNC(xQueueCreate)                \
    FUNC(xTaskCreate)                \
    FUNC(vTaskDelay)               \
    FUNC(vTaskStartScheduler)          \
    FUNC(vTaskDelayUntil)               \
    FUNC(xSemaphoreTake)               \
    FUNC(xSemaphoreGive)               \
    FUNC(xSemaphoreCreateMutex)          \

// Queue mocks
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xQueueSend, QueueHandle_t, const void*, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xQueueReceive, QueueHandle_t, void*, TickType_t);
DECLARE_FAKE_VALUE_FUNC(QueueHandle_t, xQueueCreate, UBaseType_t, UBaseType_t);

// Task mocks
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xTaskCreate, TaskFunction_t, const char*, uint16_t, void*, UBaseType_t, TaskHandle_t*);
DECLARE_FAKE_VOID_FUNC(vTaskDelay, TickType_t);
DECLARE_FAKE_VOID_FUNC(vTaskStartScheduler);
DECLARE_FAKE_VOID_FUNC(vTaskDelayUntil, TickType_t*, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xTaskDelayUntil, TickType_t*, TickType_t);
DECLARE_FAKE_VALUE_FUNC(TickType_t, xTaskGetTickCount);

// Semaphore mocks
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xSemaphoreTake, SemaphoreHandle_t, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xSemaphoreGive, SemaphoreHandle_t);
DECLARE_FAKE_VALUE_FUNC(SemaphoreHandle_t, xSemaphoreCreateMutex);

DECLARE_FAKE_VALUE_FUNC(BaseType_t, xQueueSemaphoreTake, QueueHandle_t, TickType_t);
DECLARE_FAKE_VALUE_FUNC(BaseType_t, xQueueGenericSend, QueueHandle_t, const void*, TickType_t, BaseType_t);
DECLARE_FAKE_VALUE_FUNC(QueueHandle_t, xQueueCreateMutex, uint8_t);

DECLARE_FAKE_VOID_FUNC(vAssertCalled, const char*, unsigned long);

#endif // RTOS_MOCK_H_