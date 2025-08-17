/*
 * display_manager.h
 *
 *  Created on: 10/04/2022
 *      Author: Matthew Suter, Tim Preston-Marshall, Daniel Rabbidge
 *
 *  FitnessThur9-1
 */

#ifndef STEP_COUNTER_MAIN_H_
#define STEP_COUNTER_MAIN_H_

#define M_PER_STEP 9/10
#define MAX_STR_LEN 16

#define DEBUG_STEP_INCREMENT 100
#define DEBUG_STEP_DECREMENT 500



void FlashMessage(char* toShow);
void vAssertCalled( const char * pcFile, unsigned long ulLine );

void TaskIO(void* args);
void TaskAccl(void* args);
void TaskDisplay(void* args);

#ifdef SERIAL_PLOTTING_ENABLED
void TaskSerial(void* args);
#endif


#endif /* STEP_COUNTER_MAIN_H_ */
