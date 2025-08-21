# ADR-4: Command Pattern

**Status**: Accepted

## Context
The Fitness Monitor software requires multiple input sources (buttons, UART commands, switches) to interact with other modules (step counter, display, goal tracking). Inputs need to be consistently processed and communicated across modules, while maintaining portability and testability.

Key considerations:
- Inputs (button presses, UART commands) need to trigger actions in different subsystems without tight coupling.
- The design should be maintainable, so adding new inputs or commands is simple.
- The system runs on an RTOS, with concurrency and robustness as constraints.
- Future portability (to different radios or hardware) should minimize changes outside platform-specific code.

Options:
- Command Pattern – Encapsulate each user input or client request as a command object with a uniform interface, dispatched to the relevant subsystem.
- State Pattern – Represent the system as a set of states (e.g., "showing steps," "showing distance") and transition logic that changes behaviour depending on current state.

## Decision
We chose to use the **Command Pattern** for input handling. Each input (button press, UART command, etc.) is wrapped in a command object, which knows how to invoke the correct operation on the target module (e.g., display manager, step counter manager).

## Consequences

Pros of Command Pattern:

- Decoupling: Input modules don’t need to know details of the display or step counter implementation.

- Extendibility: Adding a new command (e.g., "reset goal") requires only creating a new command object, not editing existing logic.

- Uniform handling: UART commands and button presses can be processed through the same pipeline, simplifying testing and CI/CD automation.

- Maintainability: Commands can be logged, queued, or tested in isolation.

Cons of Command Pattern:

- More boilerplate than a direct state-machine implementation.

- Slightly higher memory usage since each command is an object/function reference.

Why not State Pattern?

- The system does not primarily revolve around a single finite state machine; instead, it requires flexible and independent actions from different inputs.

- State transitions would make sense for a UI screen flow, but for input-to-action mapping, the State Pattern adds unnecessary coupling.

Risks/Drawbacks:

- If not well documented, the growing number of commands could become harder to track.

- Requires discipline to ensure commands stay small and single-purpose.

Helpful outcomes:

- Facilitates automated testing: commands can be injected into the system in test cases, ensuring consistent results.

- Supports future requirements like remote commands from a mobile app (R7), which can reuse the same command-dispatch pipeline without redesign.