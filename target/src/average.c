#include "average.h"
#include <stdbool.h>
#include <stdlib.h>

struct averageStruct {
    int16_t* values;      // Pointer to an array of values
    uint16_t size_limit;  // Maximum number of values to store
    uint16_t index;       // Current number of values stored
    bool buffer_full;       // Flag to indicate if the buffer is full
    int64_t sum;          // Sum of the values for average calculation
};


average_t* average_create(uint16_t size_limit)
{
    average_t* average = calloc(1, sizeof(average_t));
    average->values = calloc(size_limit, sizeof(int16_t));
    average->index = 0;
    average->buffer_full = false;
    average->size_limit = size_limit;
    return average;
}

int16_t average_running_avg(average_t* data)
{
    if (data->index == 0 && !data->buffer_full) {
        return 0; // Return 0 if no values have been added
    }

    if (data->buffer_full) {
        // If the buffer is full, calculate the average over the size limit
        return (int16_t)(data->sum / data->size_limit);
    } else {
        // If the buffer is not full, calculate the average over the current index
        return (int16_t)(data->sum / data->index);
    }
    
}

void average_add_value(average_t* data, int16_t value)
{
    if (data->buffer_full) {
        // Subtract the value being overwritten from sum
        data->sum -= data->values[data->index];
    }

    // Add new value
    data->values[data->index] = value;
    data->sum += value;

    // Move index forward
    data->index++;
    if (data->index >= data->size_limit) {
        data->index = 0;
        data->buffer_full = true;
    }
}

void average_free(average_t** data)
{
    if (data && *data) {
        free((*data)->values);
        free(*data);
        *data = NULL; // Set to NULL to avoid dangling pointer
    }
}