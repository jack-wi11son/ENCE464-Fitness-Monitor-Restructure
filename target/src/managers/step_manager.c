// *******************************************************
// 
// step_manager.c
//
// Handles all the step inputs using an accelerometer. 
//
//
// Ollie Saxton, Mae Cradock
// Last modified:  21/08/25
// 
// *******************************************************

#include "step_manager.h"
#include "average.h"
#include <math.h>
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "accl_hal.h"
#include "command_manager.h"
#include "goal_manager.h"

#define STEP_THRESHOLD_HIGH 270
#define STEP_THRESHOLD_LOW 235
#define DEFAULT_AVG_SIZE 20
#define MS_PER_SECOND 1000
#define RATE_ACCL_HZ 200

static average_t* average_x;
static average_t* average_y;
static average_t* average_z;
static int16_t x, y, z;
static uint8_t stepHigh;

static uint32_t stepsTaken;
static uint32_t mStepped; // metres
static SemaphoreHandle_t stepMutex; 
static bool goalReached;


void TaskStep(void* args) 
{
    TickType_t lastWakeTime = xTaskGetTickCount();
    while (1) {
        vector3_t acc = GetAccl();
        // Step logic:
        AddValueAverage(average_x, acc.x);
        AddValueAverage(average_y, acc.y);
        AddValueAverage(average_z, acc.z);
        x = AvgRunningAverage(average_x);
        y = AvgRunningAverage(average_y);
        z = AvgRunningAverage(average_z);

        uint16_t combined = sqrt(x*x + y*y + z*z);

        if (combined >= STEP_THRESHOLD_HIGH && stepHigh == 0) {
            stepHigh = 1;
            xSemaphoreTake(stepMutex, portMAX_DELAY);
            stepsTaken++;
            uint32_t currentGoal = GetCurrentGoal(); 
            if (stepsTaken < currentGoal) {
                goalReached = false;
            } else if (stepsTaken == currentGoal && !goalReached) {
                goalReached = true;
                command_t cmd = {CMD_NOTIFY_GOAL_COMPLETE, 0};
                SendCommand(cmd);
            } else {
                goalReached = true;
            }
            xSemaphoreGive(stepMutex);
            
        } else if (combined <= STEP_THRESHOLD_LOW) {
            stepHigh = 0;
        }

        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_ACCL_HZ));
    }
}

void ResetStep(void) 
{
    xSemaphoreTake(stepMutex, portMAX_DELAY);
    stepsTaken = 0;
    xSemaphoreGive(stepMutex);
}

uint32_t GetStep(void) 
{
    xSemaphoreTake(stepMutex, portMAX_DELAY);
    uint32_t tempStep = stepsTaken;
    xSemaphoreGive(stepMutex);
    return tempStep;
}

uint32_t DistanceStep(void) 
{
    xSemaphoreTake(stepMutex, portMAX_DELAY);
    mStepped = stepsTaken * M_PER_STEP;
    xSemaphoreGive(stepMutex);
    return mStepped;
}

void SetStepCountStep(uint32_t step)
{
    xSemaphoreTake(stepMutex, portMAX_DELAY);
    stepsTaken = step;
    xSemaphoreGive(stepMutex);
}

void IncrementStep(uint32_t step)
{
    xSemaphoreTake(stepMutex, portMAX_DELAY);
    stepsTaken += step;
    xSemaphoreGive(stepMutex);
}

void DecrementStep(uint32_t step)
{
    xSemaphoreTake(stepMutex, portMAX_DELAY);
    if (step > stepsTaken) {
        stepsTaken = 0;
    } else {
        stepsTaken -= step;
    }
    
    xSemaphoreGive(stepMutex);
}


void InitStep(void) 
{
    InitAccl();
    average_x = CreateAverage(DEFAULT_AVG_SIZE);
    average_y = CreateAverage(DEFAULT_AVG_SIZE);
    average_z = CreateAverage(DEFAULT_AVG_SIZE);
    stepHigh = 0;
    stepsTaken = 0;
    goalReached = false;
    stepMutex = xSemaphoreCreateMutex();
    configASSERT(stepMutex != NULL);
}
