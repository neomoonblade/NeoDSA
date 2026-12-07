#include "neodsa/linkedlist.h"

#include <stddef.h>
#include <stdio.h>
#include <memory.h>

linkedlistnode_t* linkedlist_new(linkedlistnode_t* _next_node, linkedlistnode_t* _back_node, size_t _size, const void* _element_data) {
	if(_size <= 0) {
		return NULL;
	}
	
	linkedlistnode_t* node = malloc(sizeof(linkedlistnode_t) + _size);
	
	if(node == NULL) {
		return NULL;
	}
	
	node->back = _back_node;
	node->next = _next_node;
	node->size = _size;
	node->data = node + 1;
	
	if(_element_data != NULL) {
		linkedlist_set_data(node, _element_data);
	}
	
	return node;
}

void linkedlist_set_data(linkedlistnode_t* _node, const void* _element_data) {
	memcpy(_node + 1, _element_data, _node->size);
}

linkedlistnode_t* linkedlist_traverse(linkedlistnode_t* _node, size_t _index, bool _forward) {
	linkedlistnode_t* node = _node;
	
	for(size_t i = 0; i < _index; i++) {
		if(_forward == true) {
			node = node->next;
		} else {
			node = node->back;
		}
	}
	
	return node;
}

void linkedlist_insert_next(linkedlistnode_t* _node, linkedlistnode_t* _new_node) {
	_new_node->next = _node->next;
	_new_node->back = _node;
	
	if(_node->next != NULL) {
		_node->next->back = _new_node;
	}
	
	_node->next = _new_node;
}

void linkedlist_insert_back(linkedlistnode_t* _node, linkedlistnode_t* _new_node) {
	_new_node->next = _node;
	_new_node->back = _node->back;
	
	if(_node->back != NULL) {
		_node->back->next = _new_node;
	}
	
	_node->back = _new_node;
}

void linkedlist_remove(linkedlistnode_t* _node) {
	if(_node->back != NULL) {
		_node->back->next = _node->next;
	}
	if(_node->next != NULL) {
		_node->next->back = _node->back;
	}
	_node->back = NULL;
	_node->next = NULL;
}

void linkedlist_free(linkedlistnode_t* _node) {
	linkedlist_remove(_node);
	free(_node);
}