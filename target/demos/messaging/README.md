# ENCE464 Messaging demo

A small demo of various kinds of messaging:

- Inter-task messaging using FreeRTOS message queues (both direct and encapsulated)
- Passing variable length data using FreeRTOS message buffers
- Using FreeRTOS timers to produce periodic behaviour in an event-driven task
- Interrupt-driven UART receive and response

The driver program kicks off several tasks that perform various activities:

- An OLED task manages all display output in response to messages from other tasks
- A UART task listens for serial messages (9600 baud, no parity, 1 stop bit).
  Received messages are printed on the OLED and also echoed back through the UART.
- A Ping task periodically sends messages to other tasks, and prints the
  responses it receives.
- Several Bounce tasks wait for pings and send responses.

## What you can do

The Ping task starts in an Idle state. Pressing the "Up" button should cause
a state transition, followed by periodic output generated in response to 
its pings. Pressing the button again returns to the Idle state.

```mermaid
---
title: Ping Task states
---
stateDiagram
  [*] --> Idle
  Idle --> Pinging : UP
  Pinging --> Idle : UP
  Pinging --> Pinging : Timer / Ping
```

```mermaid
---
title: User and task interactions
---
sequenceDiagram
  actor User
  participant PingTask
  participant BounceTask
  participant OledTask

  User -->> PingTask : UP
  activate PingTask

  loop Once a second
    PingTask ->> BounceTask : Ping
    BounceTask ->> PingTask : Bounce
    PingTask ->> OledTask : Print bounce
  end 

  User -->> PingTask : UP
  deactivate PingTask
```

Any message you send the Launchpad through the UART should appear on
the display.

```mermaid
---
title: Serial interactions
---
sequenceDiagram
  actor User
  participant UartEchoTask
  participant OledTask

  User -->> UartEchoTask : serial message
  UartEchoTask ->> User : "Echo: " + serial message
  UartEchoTask ->> OledTask : Print serial message

```