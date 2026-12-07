#include <stdio.h>

#include "neodsa/neodsa.h"

// testing grounds

void arraylist_print_elements(arraylist_t* _arraylist) {
	printf("ARRAY DATA:\n");
	for(int i = 0; i < _arraylist->capacity; i++) {
		printf("[%d] = %d\n", i, ((int*) _arraylist->data)[i]);
	}
	printf("\n");
}

// only works for strings
void queue_list_print_elements(queue_linked_t* _queue_linked) {
	linkedlistnode_t* iterator_node = _queue_linked->start_node;
	
	printf("QUEUE LIST DATA:\n");
	while(iterator_node != NULL) {
		printf("%s\n", *(char**) (iterator_node->data));
		
		iterator_node = iterator_node->next;
	}
}

// only works for strings
void queue_array_print_elements(queue_array_t* _queue_array) {
	printf("QUEUE ARRAY DATA:\n");
	for(int i = 0; i < _queue_array->size; i++) {
		printf("%s\n", *(char**) arraylist_get(_queue_array, i));
	}
}

int main() {
	queue_array_t queue = queue_array_new(sizeof(char*));
	
	const char* buffer = "Brochacho";
	queue_array_enqueue(&queue, &buffer);
	
	buffer = "Brotato";
	queue_array_enqueue(&queue, &buffer);
	
	buffer = "Brothemeus";
	queue_array_enqueue(&queue, &buffer);
	
	char** name = queue_array_dequeue(&queue);
	printf("Dequeued %s\n", *name);
	
	queue_array_print_elements(&queue);
	
	name = queue_array_dequeue(&queue);
	printf("Dequeued %s\n", *name);
	name = queue_array_dequeue(&queue);
	printf("Dequeued %s\n", *name);
	
	buffer = "Jesus";
	queue_array_enqueue(&queue, &buffer);
	
	queue_array_print_elements(&queue);
	
	return 0;
}