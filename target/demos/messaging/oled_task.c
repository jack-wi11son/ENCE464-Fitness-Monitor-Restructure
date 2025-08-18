/*!
  @file oled_task.c

  @brief Encapsulate the OLED

*/

#include <stdint.h>
#include <stdbool.h>

// Hardware platform libraries
#include "FreeRTOSConfig.h"
#include "OrbitOLED/OrbitOLEDInterface.h"
#include <driverlib/sysctl.h>
#include <utils/ustdlib.h>

// FreeRTOS libraries
#include <FreeRTOS.h>
#include <queue.h>
#include <task.h>

// App-specific libraries
#include "assert.h"
#include "oled_task.h"

//-----------------------------------------------------------------------------
// Configuration

#define OLED_LINE_LEN (128/8) 
#define MAX_STR_LEN OLED_LINE_LEN
static const uint32_t OLED_STACK_SIZE = 256;

// The maximum number of message that can be waiting for display at any one
// time.
static const uint32_t OLED_QUEUE_SIZE = 5; 
 

//-----------------------------------------------------------------------------
// Internal types

typedef enum { CLEAR_ALL, CLEAR_LINE, PRINT } OledEvent;

typedef struct {
    OledEvent event;
    uint32_t col;
    uint32_t row;    
    char str[MAX_STR_LEN + 1]; // Include room for NUL terminator
} OledMsg;


//-----------------------------------------------------------------------------
// Internal data

static QueueHandle_t queue;
static const char blankLine[OLED_LINE_LEN + 1] = "                ";


//-----------------------------------------------------------------------------
// Internal prototypes

static void OledTask_setup();
static void OledTask_dispatch(const OledMsg* msg);
static void OledTask(void* params);


//-----------------------------------------------------------------------------
// Public interface

void OledTask_clear() {
    const OledMsg clearMsg = {.event = CLEAR_ALL};
    xQueueSend(queue, &clearMsg, 0);
}

void OledTask_clear_line(uint32_t row) {
    const OledMsg clearMsg = {.event = CLEAR_LINE, .row=row};
    xQueueSend(queue, &clearMsg, 0);
}

void OledTask_print(const char* str, uint32_t column, uint32_t row) {
    ASSERT(str != NULL);
    
    OledMsg printMsg = {.event = PRINT, .str = {0}};

    printMsg.row = row;
    printMsg.col = column;
    ustrncpy(printMsg.str, str, MAX_STR_LEN);
    xQueueSend(queue, &printMsg, 0);
}

void OledTask_create(int16_t priority) {
    ASSERT(priority < configMAX_PRIORITIES);
    
    OLEDInitialise();

    queue = xQueueCreate(OLED_QUEUE_SIZE, sizeof(OledMsg));
    ASSERT(queue != NULL);

    xTaskCreate(&OledTask, "OLED", OLED_STACK_SIZE, NULL, priority, NULL);
}

//-----------------------------------------------------------------------------
// Internal implementation

// Update the OLED on demand
static void OledTask(void* params) {
    (void)params;
    
    static OledMsg message;

    for (;;) {
        // Wait for an event
        if (xQueueReceive(queue, &message, portMAX_DELAY) == pdTRUE) {
            OledTask_dispatch(&message);
        }
    }
}

static void OledTask_dispatch(const OledMsg* msg) {
    switch (msg->event) {
    case CLEAR_ALL:
        OLEDClear();
        break;

    case CLEAR_LINE:
        OLEDStringDraw(blankLine, 0, msg->row);
        break;        

    case PRINT:
        OLEDStringDraw(msg->str, msg->col, msg->row);
        break;

    default:
        ASSERT(false);
    }
}
