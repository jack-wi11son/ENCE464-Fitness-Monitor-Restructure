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


typedef struct stack stack_t;

stack_t* stack_create(uint8_t size_limit);

uint8_t stack_get_size(stack_t* stack);



#endif /*STACK_H_*/
