/*!
  @file bounce.h

  @brief Respond to pings

 */
#ifndef BOUNCE_H_
#define BOUNCE_H_

#include <FreeRTOS.h>
#include <queue.h>

typedef struct {
  QueueHandle_t input;   // Queue to receive pings from
} BounceTaskConfig;


// Public interface ----------------------------------------------------------

//! Initialise the bounce task
void BounceTask_init(void);

//! @param arg  pointer to a BounceTaskConfig
void BounceTask(void* arg);

#endif // BOUNCE_H_