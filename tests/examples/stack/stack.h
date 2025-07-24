#ifndef STACK_H_
#define STACK_H_

// *******************************************************
// 
// stack.h
//
// ENCE464 lab 2 - Stack TDD exercise
// 
// *******************************************************

#include <stdint.h>
#include <stdlib.h>

#define MAX_SIZE 256

typedef struct stackStruct stack_t;

stack_t* stack_create(uint8_t size_limit);

uint8_t stack_get_size(stack_t* stack);

void stack_push(stack_t* stack, uint32_t value);

uint32_t stack_pop(stack_t* stack);

#endif /*STACK_H_*/
