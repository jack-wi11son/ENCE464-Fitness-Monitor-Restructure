#include "step_manager.h"
#include "average.h"
#include <math.h>
#include "FreeRTOS.h"
#include "task.h"
#include "accl_manager.h"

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
static uint32_t workoutStartTick;

void StepCounter_Init(void) {
    average_x = CreateAverage(DEFAULT_AVG_SIZE);
    average_y = CreateAverage(DEFAULT_AVG_SIZE);
    average_z = CreateAverage(DEFAULT_AVG_SIZE);
    stepHigh = 0;
    stepsTaken = 0;
    workoutStartTick = 0;
}

void StepCounter_Reset(void) {
    stepsTaken = 0;
    workoutStartTick = 0;
}

uint32_t StepCounter_GetSteps(void) {
    return stepsTaken;
}

void TaskStepCounter(void* args) {
    TickType_t lastWakeTime = xTaskGetTickCount();
    for (;;) {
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
            stepsTaken++;
        } else if (combined <= STEP_THRESHOLD_LOW) {
            stepHigh = 0;
        }

        vTaskDelayUntil(&lastWakeTime, pdMS_TO_TICKS(MS_PER_SECOND / RATE_ACCL_HZ));
    }
}

int16_t StepCounter_GetX(void) { return x; }
int16_t StepCounter_GetY(void) { return y; }
int16_t StepCounter_GetZ(void) { return z; }