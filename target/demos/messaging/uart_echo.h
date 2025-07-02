/*!
  @file uart_echo.h

  @brief Simple UART echo interface

 */
#ifndef UART_ECHO_H_
#define UART_ECHO_H_

typedef struct {
  unsigned int oled_line;
} UartEchoTaskConfig;


// Public interface ----------------------------------------------------------

//! Initialise the UART
void UartEcho_init(void);

//! Echo values received through the UART
void UartEchoTask(void*);

#endif // UART_ECHO_H_