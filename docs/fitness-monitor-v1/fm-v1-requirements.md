<h1>Fitness Monitor v1.0 Requirements</h1>

> [!note]
> The Fitness Monitor v1.0 was originally developed as an ENCE361 project. 
> This is an edited and restructured summary of the requirements that were 
> provided to the class.

[[_TOC_]]

## Behaviour

1. The Fitness Monitor should estimate the number of steps taken by a user

2. The Fitness Monitor should estimate the distance travelled by the user

3. The Fitness Monitor should display the current estimates

   3.1. The Fitness Monitor should allow the user to choose whether to
        to see the estimated number of steps or the estimated distance

   3.2. The Fitness Monitor should allow the user to select the units
        used to display the steps or distance

4. The Fitness Monitor should allow the user to set a step goal 

   4.1. The Fitness Monitor should display progress towards the current step goal

   4.2. The Fitness Monitor should notify the user when a goal is completed

5. The Fitness Monitor should allow the user to reset the device state, 
   clearing any stored data

6. The Fitness Monitor should allow the user to put it into a "test mode"

   6.1 While the Fitness Monitor is in the "test mode" the user should be 
       able to directly modify the step count and distance without making 
       any physical steps

## Qualities and Constraints

### Design Constraints

1. The Fitness Monitor software must run on the TIVA Launchpad with Orbit Boosterpack 

2. The Fitness Monitor software should use an interrupt-driven kernel

### Usability

> [!caution]
> This requirement is not well defined. What does "robust behaviour" really
> mean?

1. The Fitness Monitor software should maintain robust behaviour at all times

## Assumptions

- Step estimation can be based on data from the accelerometer on the Orbit board
- It is acceptable to show the user _one_ of either the steps or distance.
  Options to show both at the same time could be considered, but are not 
  mandatory.