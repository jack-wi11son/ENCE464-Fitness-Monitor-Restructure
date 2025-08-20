#ifndef INPUT_MANAGER_H_
#define INPUT_MANAGER_H_

// *******************************************************
// 
// input_manager.h
//
// Queues Commands from the input command module based
// on button and switch state.
// 
//
// Mae Cradock
// Last modified: 18/08/2025
// 
// *******************************************************


// Init this library
void InitInput(void);

void TaskInput(void* args);

#endif /* INPUT_MANAGER_H_ */
