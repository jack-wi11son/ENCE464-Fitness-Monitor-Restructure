#include "FreeRTOS_mock.h"

// #ifndef TickType_t
// #define TickType_t uint32_t
// #endif

DEFINE_FAKE_VALUE_FUNC(BaseType_t, xQueueSend, QueueHandle_t, const void*, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, xQueueReceive, QueueHandle_t, void*, TickType_t);
DEFINE_FAKE_VALUE_FUNC(QueueHandle_t, xQueueCreate, UBaseType_t, UBaseType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, xTaskCreate, TaskFunction_t, const char*, uint16_t, void*, UBaseType_t, TaskHandle_t*);
DEFINE_FAKE_VOID_FUNC(vTaskDelay, TickType_t);
DEFINE_FAKE_VOID_FUNC(vTaskStartScheduler);
DEFINE_FAKE_VOID_FUNC(vTaskDelayUntil, TickType_t*, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, xTaskDelayUntil, TickType_t*, TickType_t);
DEFINE_FAKE_VALUE_FUNC(TickType_t, xTaskGetTickCount);

// Semaphore mocks
DEFINE_FAKE_VALUE_FUNC(BaseType_t, xSemaphoreTake, SemaphoreHandle_t, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, xSemaphoreGive, SemaphoreHandle_t);
DEFINE_FAKE_VALUE_FUNC(SemaphoreHandle_t, xSemaphoreCreateMutex);

DEFINE_FAKE_VALUE_FUNC(BaseType_t, xQueueSemaphoreTake, QueueHandle_t, TickType_t);
DEFINE_FAKE_VALUE_FUNC(BaseType_t, xQueueGenericSend, QueueHandle_t, const void*, TickType_t, BaseType_t);
DEFINE_FAKE_VALUE_FUNC(QueueHandle_t, xQueueCreateMutex, uint8_t);

DEFINE_FAKE_VOID_FUNC(vAssertCalled, const char*, unsigned long);