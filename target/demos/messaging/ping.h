/*!
  @file ping.h

  @brief Periodically ping another task

 */
#ifndef PING_H_
#define PING_H_

#include <FreeRTOS.h>
#include <queue.h>

typedef struct {
  QueueHandle_t reflectors;   // Queue to send pings out through
  unsigned int oled_line;
} PingTaskConfig;


// Public interface ----------------------------------------------------------

//! Initialise the ping task
void PingTask_init(void);

//! @param arg  pointer to a PingTaskConfig
void PingTask(void* arg);

#endif // PING_H_