#pragma once

#include <stdbool.h>
#include <stdlib.h>

typedef struct LinkedListNode {
	struct LinkedListNode* next; // the next node
	struct LinkedListNode* back; // the back (previous) node
	size_t size; // the size of the data
	void* data; // the pointer that points to the data
} linkedlistnode_t;

/*
 * dynamically allocates the node and returns the pointer,
 * the data is placed directly after the node is allocated
*/
linkedlistnode_t* linkedlist_new(linkedlistnode_t* _next_node, linkedlistnode_t* _back_node, size_t _size, const void* _element_data);

void linkedlist_set_data(linkedlistnode_t* _node, const void* _element_data);

// returns the current node after moving _index amount of times in _forward direction
linkedlistnode_t* linkedlist_traverse(linkedlistnode_t* _node, size_t _index, bool _forward);

// inserts _new_node after _node 
void linkedlist_insert_next(linkedlistnode_t* _node, linkedlistnode_t* _new_node);

// inserts _new_node before _node
void linkedlist_insert_back(linkedlistnode_t* _node, linkedlistnode_t* _new_node);

/*
 * removes _node and links the back node to the next node, however it does not automatically free the node
 * @see linkedlist_free(linkedlistnode_t* _node)
*/
void linkedlist_remove(linkedlistnode_t* _node);

// similar to linkedlist_remove but it frees the _node after
void linkedlist_free(linkedlistnode_t* _node);

