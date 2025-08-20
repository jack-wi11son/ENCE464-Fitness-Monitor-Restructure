// *******************************************************
// 
// average.c
//
// Average calculation module
// 
// 
//
// Mae Cradock
// Last modified: 27/07/25
// 
// *******************************************************

#include "average.h"
#include <stdbool.h>
#include <stdlib.h>

struct AverageStruct {
    int16_t* values;      // Pointer to an array of values
    uint16_t sizeLimit;  // Maximum number of values to store
    uint16_t index;       // Current number of values stored
    bool fullBuffer;       // Flag to indicate if the buffer is full
    int64_t sum;          // Sum of the values for average calculation
};


average_t* CreateAverage(uint16_t sizeLimit)
{
    average_t* average = calloc(1, sizeof(average_t));

    if (average == NULL) {
        return NULL; // Memory allocation failed
    }

    average->values = calloc(sizeLimit, sizeof(int16_t));

    if (average->values == NULL) {
        free(average); // Free the average struct if allocation fails
        return NULL; // Memory allocation failed
    }
    
    average->index = 0;
    average->fullBuffer = false;
    average->sizeLimit = sizeLimit;
    return average;
}

int16_t AvgRunningAverage(average_t* data)
{
    if (data->index == 0 && !data->fullBuffer) {
        return 0; // Return 0 if no values have been added
    }

    if (data->fullBuffer) {
        // If the buffer is full, calculate the average over the size limit
        return (int16_t)(data->sum / data->sizeLimit);
    } else {
        // If the buffer is not full, calculate the average over the current index
        return (int16_t)(data->sum / data->index);
    }
    
}

void AddValueAverage(average_t* data, int16_t value)
{
    if (data->fullBuffer) {
        // Subtract the value being overwritten from sum
        data->sum -= data->values[data->index];
    }

    // Add new value
    data->values[data->index] = value;
    data->sum += value;

    // Move index forward
    data->index++;
    if (data->index >= data->sizeLimit) {
        data->index = 0;
        data->fullBuffer = true;
    }
}

void FreeAverage(average_t* data)
{
    if (data != NULL) {
        free((data)->values);
        free(data);
        data = NULL; // Set to NULL to avoid dangling pointer
    }
}