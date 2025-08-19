# ADR-2: HAL Files

**Status**: Accepted

## Context
This project relies of a bunch of hardware modules e.g. buttons4, switches, serial interfaces and ADC. At the beginning of the project the hardware abstraction layer (HAL) code was combined with the application logic. This reduced the code readability and increase coupling. The lack of seperation made it difficult to reuse drivers across different modules, adapt to different hardwares, or simply change the hardware for the project.

Important considerations:
- Must maintain a clean seperation betweem HAL files and application code.
- Make sure the files are easy to access and are identifiable.
- Minimise coupling between HAL and application logic.
- The Fitness Monitor software should be capable of being ported to new hardware
platforms.

## Decision
We will create a `HAL/` folder to store all of our HAL sorce `.c` and header `.h` files. This will require the application files to access it using `#include "HAL/buttons4_hal.h"`.

## Consequences
By implementing these changes it improves the organisation of the project and makes it easier to maintain. However the main drawback is the file paths for the HAL files have to be updates and the file path might look a bit more complex.  