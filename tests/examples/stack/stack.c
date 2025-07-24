// *******************************************************
// 
// stack.c
//
// ENCE464 lab 2 - Stack TDD exercise
// 
// *******************************************************

#include "stack.h"

struct stackStruct {
    uint32_t* entries;
    int top;
    uint8_t size_limit;
};

stack_t* stack_create(uint8_t size_limit)
{
    if (size_limit > MAX_SIZE) {
        return NULL; // Invalid size
    }

    stack_t* stack = calloc(1, sizeof(stack_t));
    if (stack == NULL) {
        return NULL; // Allocation failed
    }

    stack->entries = calloc(size_limit, sizeof(uint32_t));
    stack->top = -1;
    stack->size_limit = size_limit;

    return stack;
}

uint8_t stack_get_size(stack_t* stack)
{
    //return 0;
    return stack->top + 1;
}

void stack_push(stack_t* stack, uint32_t value)
{
    stack->entries[stack->top++] = value;
}