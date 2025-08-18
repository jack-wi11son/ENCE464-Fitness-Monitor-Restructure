/*
 * UART_HAL.h
 *
 * Sends comma-separated values over serial to a plotter
 *
 *  Created on: 23/03/2022
 *      Author: Matt Suter
 *
 *  FitnessThur9-1
 */

#ifndef UART_HAL_H_
#define UART_HAL_H_

#include <stdint.h>

#define MAX_SERIAL_STR_LEN 128

void InitSerialHal (void); // Init this library

void SendBlockingSerialHal(const char *pucBuffer);
uint32_t SendNonBlockingSerialHal(const char *pucBuffer);

uint32_t ReceiveBlockingSerialHal(char *pucBuffer, uint32_t bufferSize);
uint32_t ReceiveNonBlockingSerialHal(char *pucBuffer, uint32_t bufferSize);

void PlotSerialHal(int16_t value1, int16_t value2, int16_t value3, int16_t value4); // Send four values over serial, to be used by a plotter program

#endif /* UART_HAL_H_ */
