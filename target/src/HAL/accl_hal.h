#ifndef ACCL_MANAGER_H_
#define ACCL_MANAGER_H_

// *******************************************************
// 
// accl_manager.h
//
// Reads and processes data from the ADXL345 accelerometer
// 
// 
//
// Ollie Saxton
// Last modified: 19/08/25
// 
// *******************************************************



#include <stdint.h> // needed to init the vector type
typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} vector3_t;

void InitAccl(void);        // set up library
vector3_t GetAccl(void);   // Return acceleration vector


#endif /* ACCL_MANAGER_H_ */
