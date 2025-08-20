#ifndef SERIAL_MANAGER_H_
#define SERIAL_MANAGER_H_

// *******************************************************
// 
// serial_manager.h
//
// An interface for receiving and sending mainly serial
// commands over UART.
// 
//
// Jack Willson
// Last modified:  13/08/2025
// 
// *******************************************************

#include <stdint.h>

#ifdef UNIT_TEST

#endif

void InitSerial(void);

void EchoSerial(void);

void TaskSerial(void* params);

void SendSerial(const char* buffer);


#ifdef UNIT_TEST

#endif // UNIT_TEST

#endif // SERIAL_MANAGER_H_