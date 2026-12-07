#pragma once

#include "arraylist.h"
#include "linkedlist.h"

#define QUEUE_ARRAY_MAX_START_SPACE 0.25f // relative to the capacity

typedef struct ArrayList queue_array_t;

typedef struct QueueLinked {
	linkedlistnode_t* start_node; // the beginning node
	linkedlistnode_t* end_node; // the end node
	size_t stride; // the size of the individual element
} queue_linked_t;

queue_array_t queue_array_new(size_t _stride);
bool queue_array_enqueue(queue_array_t* _queue_array, void* _element_data);
void* queue_array_dequeue(queue_array_t* _queue_array);
void* queue_array_peek(queue_array_t* _queue_array);

queue_linked_t queue_linked_new(size_t _stride);
bool queue_linked_enqueue(queue_linked_t* _queue_linked, void* _element_data);
linkedlistnode_t* queue_linked_dequeue(queue_linked_t* _queue_linked);
linkedlistnode_t* queue_linked_peek(queue_linked_t* _queue_linked);
