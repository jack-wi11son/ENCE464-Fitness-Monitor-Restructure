# ADR-3: Refactoring main()

**Status**: Accepted

## Context
At the beginning of the project, the whole project was mainly written in main(). This worked for the inital prototype but as the codebase expanded and got more complex it made it more difficult to read and maintain. This causes the modularity to decrease and makes debugging and reusing components hard. 

Important Considerations
- Improving readability and reduce load on main().
- Supporting modular developement to increase functionality.
- Make the code easier to read, test, debug and reuse across the whole codebase.
- Make it easier to implement more functions as the codebase increases.

## Decision
We refactored main so that it only contained high-level control. Then all functionality will be moved into dedicated files for specific functions allowing for clear code.

## Consequences
The refactoring improves the maintainability, readability, and scalibility of the codebase. It makes the code eaiser to navigate and allows other developers understand the system. The main consequence is that refactoring can introduce bugs and splitting and updating modules into files can be difficult and requires a lot of effort. 