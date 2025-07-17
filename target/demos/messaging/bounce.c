/*!
  @file bounce.c

*/

#include <stdint.h>
#include <stdbool.h>

// Hardware platform libraries
#include <utils/ustdlib.h>

// FreeRTOS libraries
#include <FreeRTOS.h>
#include <queue.h>
#include <task.h>

// App-specific libraries
#include "FreeRTOSConfig.h"
#include "assert.h"
#include "bounce.h"
#include "message.h"

//-----------------------------------------------------------------------------
// Configuration and internal state

//-----------------------------------------------------------------------------
// Internal prototypes

//-----------------------------------------------------------------------------
// Public interface

void BounceTask_init() {
    // Nothing applicable
}

// The task is structured as a simple event loop that receives "ping"
// messages and responds with a mesage containing the task name,
// ping sequence number, and tick difference between when the ping was
// sent and when the response is generated
void BounceTask(void* arg) {
    Message msg;

    ASSERT(arg != NULL);
    BounceTaskConfig* config = (BounceTaskConfig*)arg;

    ASSERT(config->input != NULL);

    for (;;) {
        if (xQueueReceive(config->input, &msg, portMAX_DELAY) == pdTRUE) {
            switch (msg.event) {
            case EV_PING:
                Message response = {
                    .event = EV_BOUNCE,
                    .bounce = {
                        .sequence_number = msg.ping.sequence_number,
                        .tick_delta =
                            (xTaskGetTickCount() - msg.ping.send_tick),
                    }};
                ustrncpy(response.bounce.task_name, pcTaskGetName(NULL),
                         configMAX_TASK_NAME_LEN);
                xQueueSend(msg.ping.response_queue, &response, 0);
                break;

            default:
                ASSERT(false);
            }
        }
    }
}

//-----------------------------------------------------------------------------
// Internal implementation
