/*!
  @file oled_task.h

  @brief Encapsulates the shared OLED resource in a task.

  In this case the module also encapsulates the messaging mechanism itself,
  which presents a function-based interface (avoiding the need to share
  queue handles), provides some additional assurance that messages will
  be well-formed (see section 8.4 of Simon's "An Embedded Software Primer",
  or the implementation of Timers in FreeRTOS), and allows an easier transition
  to other concurrency control techniques or messaging schemes (such as task
  notifications) if necessary.

  Note that the command functions run in the context of the calling task, rather
  than in the OledTask. So they should not share any data with OledTask.

 */
#ifndef OLED_TASK_H_
#define OLED_TASK_H_

#include <stdint.h>

// Public interface ----------------------------------------------------------

//! @param priority    FreeRTOS priority for the task
void OledTask_create(int16_t priority);

//! Clear the entire OLED
void OledTask_clear(void);

//! Clear a single line of the LED
//! @param row    row to clear
void OledTask_clear_line(uint32_t row);

//! Print text at the specified row and column
//! @param str    text to draw - strings longer than 32 characters are truncated
//! @param column column coordinate for the text
//! @param row    row coordinate for the text
void OledTask_print(const char* str, uint32_t column, uint32_t row);

#endif // OLED_TASK_H_