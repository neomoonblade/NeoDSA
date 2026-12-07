#include "neodsa/stack.h"

stack_t stack_new(size_t _stride) {
	return arraylist_new(_stride);
}

void* stack_peek(stack_t* _stack) {
	return arraylist_get(_stack, _stack->size - 1);
}

void stack_push(stack_t* _stack, const void* _element_data) {
	arraylist_append(_stack, _element_data);
}

void* stack_pop(stack_t* _stack) {
	if(_stack->size <= 0) {
		return NULL;
	}
	
	void* element = (char*) _stack->data + (_stack->size - 1) * _stack->stride;
	arraylist_remove(_stack, _stack->size - 1);
	
	return element;
}

bool stack_find(stack_t* _stack, const void* _element_data, size_t* _index) {
	return arraylist_find(_stack, _element_data, _index);
}
