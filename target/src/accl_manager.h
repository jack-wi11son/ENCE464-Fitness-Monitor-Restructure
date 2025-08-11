/*
 * accl_manager.h
 *
 *  Created on: 23/03/2022
 *      Author: Matt Suter
 *
 *  FitnessThur9-1
 */

#ifndef ACCL_MANAGER_H_
#define ACCL_MANAGER_H_

#include <stdint.h> // needed to init the vector type
typedef struct{
    int16_t x;
    int16_t y;
    int16_t z;
} vector3_t;

void InitAccl(void);        // set up library
vector3_t GetAccl(void);   // Return acceleration vector


#endif /* ACCL_MANAGER_H_ */
