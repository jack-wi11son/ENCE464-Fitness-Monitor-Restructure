/*!
  @file message.h

  @brief Defines a publically available set of messages that can be used
         by any task
 */
#ifndef MESSAGE_H_
#define MESSAGE_H_

#include <FreeRTOS.h>
#include <queue.h>
#include <stdint.h>

// Tag the message to indicate what type of message it is
typedef enum { EV_TIMER_TICK, EV_BUTTON_PRESS, EV_BUTTON_RELEASE, EV_PING, EV_BOUNCE } Event;

// Buttons
typedef enum { BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT } Button;

// Message is composed of an Event that identifies the type of message, and
// a union (see https://en.cppreference.com/w/c/language/union.html)
// that allows different types of data to be carried by differnet messages.
// Receiving tasks should use the event to determine how to interpret
// the message content.
typedef struct {
    Event event;

    union {
        struct {
            uint32_t sequence_number;
            TickType_t send_tick;
            QueueHandle_t response_queue;
        } ping;

        struct {
            uint32_t sequence_number;
            char task_name[configMAX_TASK_NAME_LEN];
            TickType_t tick_delta;
        } bounce;

        Button button;
    };
} Message;

#endif // MESSAGE_H_