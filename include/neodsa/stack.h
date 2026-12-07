#pragma once

#include "arraylist.h"

/*
 * A data structure that follow sthe First-In First-Out (FIFO) structure.
*/
typedef struct ArrayList stack_t;

// returns a new stack
stack_t stack_new(size_t _stride);

// returns the pointer to the last element
void* stack_peek(stack_t* _stack);

// adds a new element to a stack
void stack_push(stack_t* _stack, const void* _element_data);

// removes the top-most element in a stack
void* stack_pop(stack_t* _stack);

/* 
 * returns true if the element is found as well as its index using the _index parameter
 * however, it will return false if the element is not found and _index will remain unchanged
*/
 bool stack_find(stack_t* _stack, const void* _element_data, size_t* _index);
