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

 



void vAssertCalled( const char * pcFile, unsigned long ulLine );


#ifdef SERIAL_PLOTTING_ENABLED
void TaskSerial(void* args);
#endif


#endif /* STEP_COUNTER_MAIN_H_ */
