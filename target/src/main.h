/*
 * display_manager.h
 *
 *  Created on: 10/04/2022
 *      Author: Matthew Suter, Tim Preston-Marshall, Daniel Rabbidge
 *
 *  FitnessThur9-1
 */

#ifndef MAIN_H_
#define MAIN_H_

 



void vAssertCalled( const char * pcFile, unsigned long ulLine );


#ifdef SERIAL_PLOTTING_ENABLED
void TaskSerial(void* args);
#endif


#endif /* MAIN_H_ */
