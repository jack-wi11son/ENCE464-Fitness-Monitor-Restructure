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



typedef struct AverageStruct average_t;



average_t* CreateAverage(uint16_t sizeLimit);
int16_t AvgRunningAverage(average_t* data);
void AddValueAverage(average_t* avg, int16_t value);
void FreeAverage(average_t* data);




#endif /*AVERAGE_H_*/
