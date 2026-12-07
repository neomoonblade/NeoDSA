#include "neodsa/queue.h"

#include <stdlib.h>
#include <memory.h>
#include <string.h>

queue_array_t queue_array_new(size_t _stride) {
	return arraylist_new(_stride);
}

bool queue_array_enqueue(queue_array_t* _queue_array, void* _element_data) {
	return arraylist_append(_queue_array, _element_data);
}

void* queue_array_dequeue(queue_array_t* _queue_array) {
	if(_queue_array->size <= 0) {
		return NULL;
	}
	
	// copy dequeued element to another block of memory
	void* dequeued_element_data = malloc(_queue_array->stride);
	
	if(dequeued_element_data == NULL) {
		return NULL;
	}
		
	memcpy(dequeued_element_data, _queue_array->data, _queue_array->stride);
		
	if(arraylist_remove(_queue_array, 0) == true) {
		return dequeued_element_data;
	}
	
	free(dequeued_element_data);
	
	return NULL;
}

void* queue_array_peek(queue_array_t* _queue_array) {
	return arraylist_get(_queue_array, 0);
}

queue_linked_t queue_linked_new(size_t _stride) {
	queue_linked_t queue_linked = {};
	queue_linked.start_node = NULL;
	queue_linked.end_node = NULL;
	queue_linked.stride = _stride;
	
	return queue_linked;
}

bool queue_linked_enqueue(queue_linked_t* _queue_linked, void* _element_data) {
	linkedlistnode_t* node = linkedlist_new(NULL, NULL, _queue_linked->stride, _element_data);
	
	if(node == NULL) {
		return false;
	}
	
	// if there's no element yet
	if(_queue_linked->start_node == NULL) {
		_queue_linked->start_node = node;
		_queue_linked->end_node = node;
	} else {
		_queue_linked->end_node->next = node;
		node->back = _queue_linked->end_node;
		_queue_linked->end_node = node;
	}
	
	return true;
}

linkedlistnode_t* queue_linked_dequeue(queue_linked_t* _queue_linked) {
	if(_queue_linked->start_node == NULL) {
		return NULL;
	}
	
	linkedlistnode_t* node = _queue_linked->start_node;
	
	// if the queue only has 1 element
	if(_queue_linked->start_node->next == NULL) {
		_queue_linked->start_node = NULL;
		_queue_linked->end_node = NULL;
		return node;
	} else {
		_queue_linked->start_node = _queue_linked->start_node->next;
		_queue_linked->start_node->back = NULL;
		node->back = NULL;
		node->next = NULL;
		return node;
	}
}

linkedlistnode_t* queue_linked_peek(queue_linked_t* _queue_linked) {
	return _queue_linked->start_node;
}