// Project 1: Procedural Paradigm (C)
// Linked List Library — demonstrates pointers, structs, malloc/free
// and pass-by-value vs pass-by-address behavior via separate helpers.
#ifndef LIST_H
#define LIST_H

#include <stddef.h>  // size_t
#include <stdbool.h> // bool

// Node in a singly linked list; allocated on the heap via malloc.
typedef struct Node {
    int value;
    struct Node* next; // pointer to the next node (NULL if tail)
} Node;

// Linked list container holding head pointer and element count.
typedef struct List {
    Node* head;   // pointer to first node (NULL if empty)
    size_t size;  // number of elements in the list
} List;

// Initialize an empty list (stack-allocated List, heap-allocated Nodes later).
void list_init(List* list);

// Remove all nodes and reset the list to empty; frees heap memory.
void list_clear(List* list);

// Push a value at the front of the list.
void list_push_front(List* list, int value);

// Push a value at the back of the list.
void list_push_back(List* list, int value);

// Insert value at given index (0..size). Returns false if index > size.
bool list_insert_at(List* list, size_t index, int value);

// Remove node at index (0..size-1). Optionally returns removed value via outValue.
// Returns false if index is out of range.
bool list_remove_at(List* list, size_t index, int* outValue);

// Find the first index of a value; returns -1 if not found.
int list_find_first(const List* list, int value);

// Get current number of elements.
size_t list_size(const List* list);

// Copy list contents into a newly malloc'd array of length size.
// Returns NULL when list is empty; caller must free the returned array.
int* list_to_array(const List* list);

// Print list contents to stdout (for demonstration/testing).
void list_print(const List* list);

#endif // LIST_H
