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
    uint8_t sizeLimit;
};

// Create a new stack with a specified size limit
stack_t* stack_create(uint8_t sizeLimit)
{
    // if (sizeLimit > MAX_SIZE) {
    //     return NULL; // Invalid size
    // }

    // Allocate memory for the stack structure
    stack_t* stack = calloc(1, sizeof(stack_t));
    // if (stack == NULL) {
    //     return NULL; // Allocation failed
    // }

    // Allocate memory for the stack entries
    stack->entries = calloc(sizeLimit, sizeof(uint32_t));

    // Init stack properties
    stack->top = 0;
    stack->sizeLimit = sizeLimit;

    return stack;
}

// Return the number of elements in the stack
uint8_t stack_get_size(stack_t* stack)
{
    return stack->top;
}

// Push a value onto the stack
void stack_push(stack_t* stack, uint32_t value)
{
    stack->entries[stack->top++] = value;
}

// Pop a value from the stack
uint32_t stack_pop(stack_t* stack)
{
    if (stack->top == 0) {
        return 0; // Stack is empty
    }
    
    uint32_t value = stack->entries[stack->top - 1];
    stack->top--;
    return value;
}