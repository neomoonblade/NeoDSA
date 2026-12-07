#pragma once

#include <stdlib.h>
#include <stdbool.h>

#define ARRAYLIST_INITIAL_CAPACITY 10
#define ARRAYLIST_GROWTH_FACTOR 1.5f // how much the arraylist should grow when it reaches max capacity

/*
 * An array that dynamically resizes itself to fit more elements.
 * @warning Data may fail to be allocated. If that is the case, stride, size, and capacity will be set to 0.
*/
typedef struct ArrayList {
	void* data; // the data of the arraylist
	size_t stride; // the size of the individual data
	size_t size; // the amount of elements currently in the arraylist
	size_t capacity; // the amount of elements the arraylist can hold
} arraylist_t;

// returns a new arraylist
arraylist_t arraylist_new(size_t _stride);

/*
 * finds the first occurrence of _element_data
 * returns true if _element_data is found in the arraylist and
 * the _index pointer will be set to its index
 * _index can be set to NULL
*/
bool arraylist_find(const arraylist_t* _arraylist, const void* _element_data, size_t* _index);

// adds an element at the end of the arraylist
bool arraylist_append(arraylist_t* _arraylist, const void* _element_data);

// inserts an element and moves surrounding elements to create space for the inserted element
bool arraylist_insert(arraylist_t* _arraylist, const void* _element_data, size_t _index);

// removes an element and moves the surrounding elements to the removed element's place
bool arraylist_remove(arraylist_t* _arraylist, size_t _index);

// returns a pointer to the element
void* arraylist_get(const arraylist_t* _arraylist, size_t _index);

// frees the memory and sets all arraylist properties to 0
void arraylist_free(arraylist_t* _arraylist);

// prints every property of the arraylist except for the data
void arraylist_print_info(const arraylist_t* _arraylist);
