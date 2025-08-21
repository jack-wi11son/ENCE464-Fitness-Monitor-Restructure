<h1>Fitness Monitor v2.0 Specification</h1>

> [!note]
> The Fitness Monitor v1.0 was originally developed as an ENCE361 project. This specification is the updated Fitness Monitor v2.0 Specification. Which has been edited and modified to represent better code practises.

[[_TOC_]]

## Inputs
### Physical Inputs
| Name          | TIVA input | Description |
| ---           | ---        | ---         |
| ScrollWheel   | AIN0       | Provided by the potentiometer on the Orbit board, which produces an analogue signal on pin AIN0 |
| RESET         | n/a        | The RESET button on the TIVA board |
| UP            | GPIO E0    | Button located on Orbit board |
| DOWN          | GPIO D2    | Button located on Orbit board |
| LEFT          | GPIO F4    | Button located on TIVA board |
| RIGHT         | GPIO F0    | Button located on TIVA board |
| SW1           | GPIO A7    | Switch located on Orbit board |
| Accelerometer | I2C        | ADXL345 accelerometer located on the Orbit Board. Provides 3-axis acceleration measurements. |

### Wireless/UART Inputs
See [Python UART tool](../../utils/fitness-monitor-serial.py) and the [README](../../utils/README.md) for a simple tool to interact with the step counter device over UART.
| Function  | Command Syntax | Description |
| ---           | ---        | ---         |
| Get Device Data | get       | Get device data and send JSON (e.g., steps, distance) |
| Next Screen     | CMD_NEXT_SCREEN | Cycle to next display screen |
| Previous Screen | CMD_PREV_SCREEN | Cycle to previous display screen |
| Change Units    | CMD_CHANGE_UNITS    | Change units (e.g., km/miles, steps/dist) |
| Set Debug       | CMD_SET_DEBUG_MODE `0/1`   | Set debug/test mode on or off |
| Set Step Value  | CMD_SET_STEP_GOAL_VAL `val`    | Set a new step goal to a value |
| Set Step ADC    | CMD_SET_STEP_GOAL_ADC    | Set a new step goal using ADC value |
| Reset Device    | CMD_RESET_COUNTER       | Reset device state/data |
| Notify Goal Complete   | CMD_NOTIFY_GOAL_COMPLETE | Notify user goal is completed |
| Set Step Count         | CMD_SET_STEP_COUNT `val`      | Directly set step count (used in debug/test mode) |
| Increment Step Count   | CMD_INC_STEP_COUNT `val`      | Increment step count (manual/test input or debug) |
| Decrement Step Count   | CMD_DEC_STEP_COUNT `val`      | Decrement step count (manual/test input or debug) |

UART command string format: `fm!CMD_SET_STEP_COUNT!25` (the second `!val` is optional for commands that dont require a parameter)

## Outputs

The output is an OLED display located on the Orbit board. From the perspective of the Fitness Monitor software the interface to the OLED is the
[`OrbitOLED` library](../../target/libs/OrbitOLED).

The OLED should display one of three different screens:

- _Steps_
: Shows the steps counted since the last reset or power cycle.

- _Distance_
: Shows the estimated total distance travelled since the last reset or 
  power cycle.

- _Set Goal_
: Shows a _new step goal_ value derived from the ScrollWheel input.

#### UART Response Schema
Every UART command shall receive a JSON response of the form:
```json
{
  "status": "ok",
  "msg": "Error message (if status=error)"
}
```
The `get` command should respond with a JSON with at least these items:
```json
{
  "status": "ok",
  "steps": 1345,
  "dist": 1.12,
  "goal": 5000,
  "stepUnit": "steps",
  "distUnit": "km",
  "screen": "Steps",
  "mode": "Operational",
  "msSinceReset": 123456
}
```

## Modes

The Fitness Monitor has two different modes:

1. _Operational Mode_: UP and DOWN buttons control units, step goals, and
   reset behaviour
2. _Test Mode_: UP and DOWN buttons provide direct control over stored steps
   and distance

The mode is determined by the state of the SW1 input.


```mermaid
---
title: Fitness Monitor Modes
---
stateDiagram-v2
   direction LR
   operational: Operational Mode 
   test: Test Mode   
   operational --> test : SW1 moves UP
   operational --> test : SW1 moves UP OR UART CMD_SET_DEBUG_MODE=1
   test --> operational : SW1 moves DOWN
   test --> operational : SW1 moves DOWN OR UART CMD_SET_DEBUG_MODE=0
```

## Behaviour

1. Screen Display & Navigation

   1.1 At power-on or reset, the OLED shall display the Steps screen.

   1.2 LEFT/RIGHT buttons change screens according to the transition table below.

   1.3 Screen shall refresh at least every 200 ms.

   | Current Screen   | Button  | Next Screen   |
   | ---              | ---     | ---           |
   | _Steps_          | LEFT    | _Distance_    |
   | _Steps_          | RIGHT   | _Set Goal_    |
   | _Distance_       | LEFT    | _Set Goal_    |
   | _Distance_       | RIGHT   | _Steps_       |
   | _Set Goal_       | LEFT    | _Steps_       |
   | _Set Goal_       | RIGHT   | _Distance_    |

   ```mermaid
   ---
   Screen Transition Diagram
   ---
   stateDiagram-v2
      Steps --> Distance : LEFT
      Steps --> SetGoal : RIGHT
      Distance --> Steps : RIGHT
      Distance --> SetGoal : LEFT
      SetGoal --> Distance : RIGHT
      SetGoal --> Steps : LEFT 
      SetGoal: Set Goal       
   ```

2. Step Detection

   2.1 Accelerometer sampled at 100 Hz minimum.

   2.2 Step events are detected and increment the step count.

   2.3 Distance updated at least once per screen refresh.
   
3. Displayed measurements should be accompanied by units

   3.1. Two different units should be available for each kind of measurement:

   | Measurement | Default unit  | Display as | Alternative unit  | Display as |
   | ---         | ---           | ---        | ---               | ---        |
   | steps       | count of steps| "steps"    | percentage of goal| "%"        |
   | distance    | kilometres    | "km"       | miles             | "miles"    |

   3.2. While in _Operational Mode_, when the UP button is pressed the 
        currently selected display units should toggle. 

   3.3. The displayed number should correspond to the currently selected 
        display units. 

4. While on the _Set Goal_ screen: 

   4.1. The displayed _new step goal_ should initially be the current
        _step goal_ value

   4.2. AIN0 signals indicating that the ScrollWheel is rotating clockwise 
        should increase the displayed _new step goal_.

   4.3. AIN0 signals indicating that the ScrollWheel is rotating anti-clockwise
        should decrease the displayed _new step goal_.

   4.4. The displayed _new step goal_ should increment or decrement in 
        units of 100 steps. 
   
   4.5. While in _Operational Mode_, When the DOWN button is briefly pushed 
        the _step goal_ should be set to the displayed _new step goal_ 

5. Reset
   | Stored Value   | Default   |
   | ---            | ---       |
   | steps          | 0         |
   | distance       | 0         |
   | goal           | 1000      |

   5.1 When the RESET button is pressed the software should restart and return 
       the stored step, distance, and goal values to their defaults.

   5.2 While in _Operational Mode_ and _not_ on the _Set Goal_ screen, 
       when the DOWN button is pressed for a "long" duration the stored step 
       and distance values should be reset to their defaults.

6. While in _Operational Mode_, short vs long press distinction shall be reflected on OLED within 2000 ms.

7. While in _Test mode_:

   7.1. When the UP button is pressed no matter what duration the step count should increment by 100
        and the distance should increment by 0.09 km.

   7.2. When the DOWN button is pressed no matter what duration the step count should decrement by 500 and the distance should decrement by 0.45 km.

8. The Fitness Monitor shall provide a client/server interface to a mobile app
   (the client) through a wireless network connection (see [Assumptions](#assumptions)).

   8.1. The Fitness Monitor shall act as a server that produces a single response
        to each command or query from the client.

   8.2. The Fitness Monitor must format all responses as strings containing
        [JSON](https://en.wikipedia.org/wiki/JSON) objects.

   8.3. Every response must contain a `"status"` field with a value of `"ok"`
        (indicating that the command or query was successful)
        or `"error"` (indicating that the command or query failed or was 
        not understood).        

   8.4. The Fitness Monitor shall provide a set of commands that allow the
        client to perform all actions available through the user interface
        (_Behaviour.3._ through _Behaviour.6._).       

   8.5. Each command or query must be prefixed by the string `"fm!"`.

   8.6. The Fitness Monitor shall respond to an `"fm!get"` query with 
        a JSON object containing at least the following data:

     - Step count
     - Distance travelled in km
     - Step goal
     - Step unit setting
     - Distance unit setting
     - Current screen name
     - Current mode name
     - Time in milliseconds since last reset

## RTOS Task Structure
-------------------

| Task               | Priority | Description                                                                 |
| ------------------ | -------- | --------------------------------------------------------------------------- |
| `InputTask`        | Normal     | Reads buttons, scrollwheel, and SW1. Posts events to queues.                |
| `StepCounterTask`  | High     | Samples accelerometer @100 Hz, filters, detects steps.                      |
| `DisplayTask`      | Normal   | Updates OLED screen every 250 ms.                                           |
| `UARTServerTask`   | Normal   | Handles incoming UART commands, responds with JSON.                         |
| `CommandManagerTask` | Normal | Dispatches parsed commands to managers (goal, units, reset).                 |
| `GoalManagerTask`  | Normal      | Monitors goal progress and triggers notifications.                          |

- Tasks shall communicate via **FreeRTOS queues and mutexes**.  
- A system-wide assertion failure (e.g., queue allocation fails) shall trigger **vAssertCalled**,  
which executes a blocking LED blink routine.


## Error Handling

- If any hardware or memory initialisations fail → blink LED at 1 Hz indefinitely.

- If queue/mutex creation fails → trigger vAssertCalled.

- Use static asserts on configurations that may be changed and assert their quality.

## Qualities

1. UART commands shall be responded to within 100 ms under nominal load.
   
2. The software should respond to all button and scrollwheel events within 200ms of the pyhsical input occuring. This is so it occurs before the screen refreshes. This is applied to all user inputs.

3. Unit tests shall cover >80% of command handling, goal management, and input parsing logic.

## Constraints

1. The Fitness Monitor software must run on the TIVA Launchpad with Orbit Boosterpack 

2. The Fitness Monitor software shall be built on a Real-Time Operating System.

3. Hardware interaction shall be abstracted through HAL modules so that platform changes require minimal modification outside of clearly identified `target/src` files.

4. A Command Manager shall provide a single point of dispatch for commands, ensuring that new I/O mechanisms (e.g., a wireless module) can be integrated without modifying high-level application code.

5. Automated unit and module tests shall be provided and executed in the GitLab CI/CD pipeline.

### Portability

1. The Fitness Monitor software shall be capable of being ported to new hardware
   platforms by making only the following changes:
   
   - Updating build scripts to support the new platform   
   - Changing configuration file values
   - Replacing platform libraries (TivaWare and OrbitOLED) 
   - Modifying a clearly identified subset of `target/src` files that
     are responsible for platform-specific operations.

2. The Fitness Monitor software shall be capable of being modified to communicate
   using a different wireless network device _without_ making changes
   to the high-level protocol defined in R7, and by making only the 
   following changes to the source code:

   - Updating build scripts to support the new communications device
   - Changing configuration file values
   - Adding third-party libraries required to support the new communications device
   - Modifying a clearly identified subset of `target/src` files that
     are responsible for communications device-specific operations.

