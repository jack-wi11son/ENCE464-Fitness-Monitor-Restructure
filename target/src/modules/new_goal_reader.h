#ifndef NEW_GOAL_READER_H_
#define NEW_GOAL_READER_H_

// *******************************************************
// 
// new_goal_reader.h
//
// Reads the new goal from the user, and stores it in a global variable
//
// Jack Willson
// Last modified:  11/08/25
// 
// *******************************************************

#include <stdint.h>

#ifdef UNIT_TEST
#include "FreeRTOS_mock.h"
#endif

void InitGoal (void);

void UpdateGoal(void);

uint32_t GetNewGoal(void);

#endif //NEW_GOAL_READER_H_
