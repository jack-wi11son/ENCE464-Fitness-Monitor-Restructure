#ifndef AVERAGE_H_
#define AVERAGE_H_

#include <stdint.h>


/*******************************************************
 *
 * average.h
 *
 * Support for calculating the average of a set of values.
 *
 * Mae Cradock
 * Last modified:  27/7/25
 *
 ********************************************************/



typedef struct averageStruct average_t;



average_t* average_create(uint16_t size_limit);
int16_t average_running_avg(average_t* data);
void average_add_value(average_t* avg, int16_t value);
void average_free(average_t** data);




#endif /*AVERAGE_H_*/
