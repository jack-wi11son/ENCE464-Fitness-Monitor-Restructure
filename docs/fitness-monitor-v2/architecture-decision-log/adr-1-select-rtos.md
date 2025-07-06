# ADR-1: Select RTOS

**Status**: Accepted

## Context
We want to move the Fitness Monitor from a bare-metal design to one running on a 
preemptive Real-Time Operating System (RTOS) to support addition of new 
features in the long-term, allow for future transitions to different hardware 
platforms, and support potential IoT-style network connectivity. The initial 
effort to port from bare-metal needs to be accomplished in less than 
6 weeks (part-time).

The RTOS should support the current TIVA platform and be portable to a 
wide range of other hardware platforms. It should also be actively developed 
and maintained. It's preferable that the RTOS be open source. 

Suitable open-source alternatives include: FreeRTOS, ChibiOS, NuttX,
Zephyr OS, and AzureRTOS/ThreadX. FreeRTOS appears to have
several advantages over the other alternatives: 

- Fairly straightforward path for migrating from a bare-metal design
    - Comparatively simple, allowing for faster ramp-up time
    - Can work within existing build system
- Extensive documentation and on-line support
- Broadly popular with successful use in comparable systems (ESP32, PebbleOS).

## Decision

The Fitness Monitor 2.0 design will be built on 
[FreeRTOS](https://www.freertos.org/). 

## Consequences

Alternatives such as Zephyr OS and ChibiOS offer a much larger set of features
and hardware abstractions than FreeRTOS. There is a risk of increased costs in 
the future due to greater porting effort or the need to implement features
not provided by FreeRTOS. 

We already have some example FreeRTOS applications running on the TIVA 
Launchpad that could help to accelerate the Fitness Monitor design effort.