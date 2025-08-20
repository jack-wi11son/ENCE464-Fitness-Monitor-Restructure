#ifndef NEW_GOAL_READER_H_
#define NEW_GOAL_READER_H_

//*****************************************************************************
//
// goal_manager.c - interrupt-driven ADC interface that creates a new step goal
// and stores a current goal.
//
// Adapted from ADCdemo1.c by P.J. Bones (UCECE)
// Jack Willson
// Last modified:  20/08/25
//
//*****************************************************************************
// Based on the 'convert' series from 2016
//*****************************************************************************

#include <stdint.h>

#ifdef UNIT_TEST
#include "FreeRTOS_mock.h"
#endif

void InitGoal(void);

void TaskGoal(void* args);

uint32_t GetCurrentGoal(void);

uint32_t GetNewGoal(void);

void SetNewADCGoal(uint32_t param);

void SetNewValueGoal(uint32_t param);


#endif //NEW_GOAL_READER_H_
