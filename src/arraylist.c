#include "neodsa/arraylist.h"

#include <stdio.h>
#include <memory.h>
#include <stdlib.h>
#include <string.h>

static bool arraylist_grow(arraylist_t* _arraylist, float _growth_factor) {
	size_t capacity = _arraylist->capacity * _growth_factor;
	void* reallocated_memory = realloc(_arraylist->data, capacity * _arraylist->stride);
	
	if(reallocated_memory == NULL) {
		return false;
	}
	
	_arraylist->capacity = capacity;
	_arraylist->data = reallocated_memory;
	
	return true;
}

static bool arraylist_shrink(arraylist_t* _arraylist) {
	size_t capacity = _arraylist->size * ARRAYLIST_GROWTH_FACTOR;
	
	if(capacity <= ARRAYLIST_INITIAL_CAPACITY) {
		capacity = ARRAYLIST_INITIAL_CAPACITY;
	}
	
	void* reallocated_memory = realloc(_arraylist->data, capacity * _arraylist->stride);
	
	if(reallocated_memory == NULL) {
		return false;
	}
	
	_arraylist->data = reallocated_memory;
	_arraylist->capacity = capacity;
	
	return true;
}

static bool arraylist_should_grow(arraylist_t* _arraylist) {
	return _arraylist->size + 1 >= _arraylist->capacity;
}

static bool arraylist_should_shrink(arraylist_t* _arraylist) {
	return _arraylist->size * ARRAYLIST_GROWTH_FACTOR < _arraylist->capacity;
}

arraylist_t arraylist_new(size_t _stride) {
	if(_stride <= 0) {
		return (arraylist_t) { 0 };
	}
	
	arraylist_t arraylist = {
		.data = malloc(ARRAYLIST_INITIAL_CAPACITY * _stride),
		.stride = _stride,
		.size = 0,
		.capacity = ARRAYLIST_INITIAL_CAPACITY
	};
	
	if(arraylist.data == NULL) {
		arraylist.stride = 0;
		arraylist.capacity = 0;
	}
	
	return arraylist;
}

bool arraylist_find(const arraylist_t* _arraylist, const void* _element_data, size_t* _index) {
	for(size_t i = 0; i < _arraylist->size; i++) {
		if(memcmp((char*) _arraylist->data + i * _arraylist->stride, _element_data, _arraylist->stride) == 0) {
			if(_index != NULL) {
				*_index = i;
			}
			
			return true;
		}
	}
	
	return false;
}

bool arraylist_append(arraylist_t* _arraylist, const void* _element_data) {
	if(arraylist_should_grow(_arraylist) == true && arraylist_grow(_arraylist, ARRAYLIST_GROWTH_FACTOR) == false) {
		return false;
	}
	
	memcpy((char*) _arraylist->data + (_arraylist->size * _arraylist->stride), _element_data, _arraylist->stride);
	_arraylist->size++;
	
	return true;
}

bool arraylist_insert(arraylist_t* _arraylist, const void* _element_data, size_t _index) {
	if(arraylist_should_grow(_arraylist) == true && arraylist_grow(_arraylist, ARRAYLIST_GROWTH_FACTOR) == false) {
		return false;
	}
	
	if(_index < _arraylist->size - 1) {
		// move all elements after _index forward
		size_t elements_buffer_size = (_arraylist->size - _index) * _arraylist->stride;
		void* elements_buffer = malloc(elements_buffer_size);
		memcpy(elements_buffer, (char*) _arraylist->data + (_index * _arraylist->stride), elements_buffer_size);
		memcpy((char*) _arraylist->data + ((_index + 1) * _arraylist->stride), elements_buffer, elements_buffer_size);
		
		// add element
		memcpy((char*) (_arraylist->data) + _index * _arraylist->stride, _element_data, _arraylist->stride);
		_arraylist->size++;
	} else if(_index >= _arraylist->size) {
		// add element at the end of the list regardless if index is further than the size
		return arraylist_append(_arraylist, _element_data);
	}
	
	return true;
}

bool arraylist_remove(arraylist_t* _arraylist, size_t _index) {
	if(_arraylist->size == 0) {
		return true;
	}
	
	if(arraylist_should_shrink(_arraylist) == true && arraylist_shrink(_arraylist) == false) {
		return false;
	}
	
	if(_index < _arraylist-> size - 1) {
		// move all elements after _index backward and override the element being removed
		size_t elements_buffer_size = (_arraylist->size - _index - 1) * _arraylist->stride;
		void* elements_buffer = malloc(elements_buffer_size);
		memcpy(elements_buffer, (char*) _arraylist->data + (_index + 1) * _arraylist->stride, elements_buffer_size);
		memcpy((char*) _arraylist->data + (_index * _arraylist->stride), elements_buffer, elements_buffer_size);
		_arraylist->size--;
	} else if(_index >= _arraylist->size - 1) {
		// just decrease the size to ignore the last element
		_arraylist->size--;
	}
	
	return true;
}

void* arraylist_get(const arraylist_t* _arraylist, size_t _index) {
	return (char*) _arraylist->data + (_index * _arraylist->stride);
}

void arraylist_free(arraylist_t* _arraylist) {
	free(_arraylist->data);
	_arraylist->data = NULL;
	_arraylist->stride = 0;
	_arraylist->capacity = 0;
	_arraylist->size = 0;
}

void arraylist_print_info(const arraylist_t* _arraylist) {
	printf("ARRAYLIST INFO:\n");
	printf("\tdata = %s\n", _arraylist->data == NULL ? "NULL" : "{ ... }");
	printf("\tstride = %lu\n", _arraylist->stride);
	printf("\tsize = %lu\n", _arraylist->size);
	printf("\tcapacity = %lu\n", _arraylist->capacity);
}
