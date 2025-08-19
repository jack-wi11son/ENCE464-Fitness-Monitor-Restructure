#ifndef STEP_COUNTER_H_
#define STEP_COUNTER_H_

#include <stdint.h>
#include "accl_manager.h"

void StepCounter_Init(void);
void StepCounter_UpdateFromAccl(vector3_t acc);
uint32_t StepCounter_GetSteps(void);
void StepCounter_Reset(void);

int16_t StepCounter_GetX(void);
int16_t StepCounter_GetY(void);
int16_t StepCounter_GetZ(void);

#endif