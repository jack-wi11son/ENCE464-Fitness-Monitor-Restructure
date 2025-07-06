<h1>Fitness Monitor v2.0 Requirements</h1>

> [!tip] Extends Fitness Monitor v1.0 Requirements
> The Fitness Monitor v2.0 Tequirements extend the 
> [Fitness Monitor v1.0 Requirements](../fitness-monitor-v1/fm-v1-requirements.md).
> Requirements listed here are either in addition to the v1.0 requirements or,
> where noted by a "diff", _supersede_ the v1.0 requirements.

[[_TOC_]]

## Behaviour

> [!important]
> See 
> [Fitness Monitor v1.0 Requirements](../fitness-monitor-v1/fm-v1-requirements.md)
> for _Behaviour.1._ through _Behaviour.6._

7. The Fitness Monitor should provide a client/server interface to a mobile app
   (the client) through a wireless network connection (see [Assumptions](#assumptions)).

   7.1. The Fitness Monitor should act as a server that produces a single response
        to each command or query from the client

   7.2. The Fitness Monitor must format all responses as strings containing
       [JSON](https://en.wikipedia.org/wiki/JSON) objects.

   7.3. Every response must contain a `"status"` field with a value of `"ok"`
        (indicating that the command or query was successful)
        or `"error"` (indicating that the command or query failed or was 
        not understood).        

   7.4. The Fitness Monitor should provide a set of commands that allow the
        client to perform all actions available through the user interface
        (_Behaviour.3._ through _Behaviour.6._)       

   7.5. Each command or query must be prefixed by the string `"fm!"`

   7.6. The Fitness Monitor should respond to an `"fm!get"` query with 
        a JSON object containing at least the following data:

     - Step count
     - Distance travelled in km
     - Step goal
     - Step unit setting
     - Distance unit setting
     - Current screen name
     - Current mode name
     - Time in milliseconds since last reset

## Qualities and Constraints

### Design Constraints

> [!warning] Supersedes 
> [Fitness Monitor v1.0 Requirements](../fitness-monitor-v1/fm-v1-requirements.md)
> _Design Constraints.2_

{- - 2. The Fitness Monitor software should use an interrupt-driven kernel -}<br/>
{+ + 2. The Fitness Monitor software should be built on a Real-Time Operating System +}

### Portability

1. The Fitness Monitor software should be capable of being ported to new hardware
   platforms by making only the following changes:
   
   - Updating build scripts to support the new platform   
   - Changing configuration file values
   - Replacing platform libraries (TivaWare and OrbitOLED) 
   - Modifying a clearly identified subset of `target/src` files that
     are responsible for platform-specific operations.

2. The Fitness Monitor software should be capable of being modified to communicate
   using a different wireless network device _without_ making changes
   to the high-level protocol defined in R7, and by making only the 
   following changes to the source code:

   - Updating build scripts to support the new communications device
   - Changing configuration file values
   - Adding third-party libraries required to support the new communications device
   - Modifying a clearly identified subset of `target/src` files that
     are responsible for communications device-specific operations.

### Maintainability

1. All _new_ features added to the Fitness Monitor should be covered by 
   automated unit tests

## Assumptions

- The initial hardware implementation will provide the wireless network connection 
  using an _external_ radio device that interfaces to the TIVA 
  through a UART. The software should be designed to send and receive messages
  through a TIVA UART. 
- _Future_ iterations of the product will move to a microcontroller with 
  an onboard radio device (BLE or similar) and will communicate by directly
  controlling the onboard radio.
