#ifndef STEP_COUNTER_H_
#define STEP_COUNTER_H_

#include <stdint.h>
#include "accl_manager.h"

#define M_PER_STEP 9/10

void StepCounter_Init(void);
void StepCounter_Reset(void);
uint32_t StepCounter_GetSteps(void);
void TaskStepCounter(void* args);

int16_t StepCounter_GetX(void);
int16_t StepCounter_GetY(void);
int16_t StepCounter_GetZ(void);

#endif