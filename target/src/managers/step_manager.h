#ifndef STEP_COUNTER_H_
#define STEP_COUNTER_H_

// *******************************************************
// 
// step_manager.h
//
// Handles all the step inputs using an accelerometer. 
//
//
// Ollie Saxton, Mae Cradock
// Last modified:  21/08/25
// 
// *******************************************************

#include <stdint.h>

#define M_PER_STEP 9/10

void InitStep(void);
void ResetStep(void);
uint32_t GetStep(void);
void TaskStep(void* args);
uint32_t DistanceStep(void);
void SetStepCountStep(uint32_t step);
void IncrementStep(uint32_t step);
void DecrementStep(uint32_t step);

#endif