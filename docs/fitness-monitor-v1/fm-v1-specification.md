<h1>Fitness Monitor v1.0 Specification</h1>

> [!note]
> The Fitness Monitor v1.0 was originally developed as an ENCE361 project. 
> This is an edited, restructured, and expanded version of the "User Interface 
> Specification" that was provided to the ENCE361 class. A few notes and warnings 
> relevant to ENCE464 have also been included.

[[_TOC_]]

## Inputs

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

## Outputs

The output is an OLED display located on the Orbit board. From the perspective
of the Fitness Monitor software the interface to the OLED is the
[`OrbitOLED` library](../../target/libs/OrbitOLED).

The OLED should display one of three different screens:

_Steps_
: Shows the steps counted since the last reset or power cycle

_Distance_
: Shows the estimated total distance travelled since the last reset or 
  power cycle

_Set Goal_
: Shows a _new step goal_ value derived from the ScrollWheel input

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
   [*] --> operational
   operational --> test : SW1 UP
   test --> operational : SW1 DOWN
```

## Behaviour

1. Screen display and navigation should follow the state transitions defined
   below

   1.1. When powered on or reset the OLED should display the _Steps_ screen

   1.2. When the LEFT button or RIGHT button is pressed the displayed screen 
        should change as shown below:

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
   title: Screen Transition Diagram
   ---
   stateDiagram-v2
      direction LR

      [*] --> Steps     
      Steps --> Distance : LEFT
      Steps --> SetGoal : RIGHT
      Distance --> Steps : RIGHT
      Distance --> SetGoal : LEFT
      SetGoal --> Distance : RIGHT
      SetGoal --> Steps : LEFT 
      SetGoal: Set Goal       
   ```

> [!note]
> How rapidly does the accelerometer need to be read? The interval between
> accelerometer readings (and the general assumption in digital signal
> processing that sample intervals are constant) will produce a deadline
> for accelerometer signal processing.

2. When a step event is detected in the I2C accelerometer signal the current
   step count should be incremented by 1.

   2.1. The estimated distance travelled should be updated at least as 
        frequently as the step count
   
3. Displayed measurements should be accompanied by units

   3.1. Two different units should be available for each kind of measurement:

   | Measurement | Default unit  | Display as | Alternative unit  | Display as |
   | ---         | ---           | ---        | ---               | ---        |
   | steps       | count of steps| "steps"    | percentage of goal| "%"        |
   | distance    | kilometres    | "km"       | miles             | "miles"    |

   3.2. While in _Operational Mode_, when the UP button is pressed the 
        currently selected display units should toggle 

   3.3. The displayed number should correspond to the currently selected 
        display units 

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

> [!warning]
> The duration of "long" and "short" are _To Be Determined_ deadlines.
> They should be determined and clearly specified in your finished spec.
> The nature of the "feedback" is also poorly defined here, and should
> be made more clear in your spec.

6. While in _Operational Mode_, when the DOWN button is pressed the display 
   should provide feedback to the user that distinguishes between "long" and 
   "short" presses.

7. While in _Test mode_:

   7.1. When the UP button is pressed the step count should increment by 100
        and the distance should increment by 0.09 km.

   7.2. When the DOWN button is pressed the step count should decrement by 500 
        and the distance should decrement by 0.45 km.

## Qualities

> [!warning]
> The terms "reliably" and "in real time" are not well defined in the specs
> listed below. You may want to give some thought to what these specs are
> really asking for.
>
> - The term "reliably" implies a low rate of failure to respond. But how
>   low is "low"?
> - The term "real time" suggests some kind of deadline for responses. But
>   what would be a reasonable deadline? And should it be the same for every
>   kind of user input?

1. The software should respond reliably to button presses 
   and the ScrollWheel.

2. The software should respond in real time button presses 
   and the ScrollWheel.


