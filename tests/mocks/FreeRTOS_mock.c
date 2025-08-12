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

// TickType_t test_tick;
// TickType_t* test_tick_ptr;