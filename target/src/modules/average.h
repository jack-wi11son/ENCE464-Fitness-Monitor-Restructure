#ifndef AVERAGE_H_
#define AVERAGE_H_

// *******************************************************
// 
// average.h
//
// Average calculation module
// 
// 
//
// Mae Cradock
// Last modified: 27/07/25
// 
// *******************************************************

#include <stdint.h>

typedef struct AverageStruct average_t;



average_t* CreateAverage(uint16_t sizeLimit);
int16_t AvgRunningAverage(average_t* data);
void AddValueAverage(average_t* avg, int16_t value);
void FreeAverage(average_t* data);




#endif /*AVERAGE_H_*/
