#include "list.h"
#include <stdlib.h> // malloc, free
#include <stdio.h>  // printf

// Initialize the list to an empty state (head=NULL, size=0).
// The List can live on the stack; nodes will be heap-allocated.
void list_init(List* list) {
    // List itself can be on the stack; nodes will be on the heap.
    list->head = NULL;
    list->size = 0;
}

// Free all heap-allocated nodes and reset the list to empty.
void list_clear(List* list) {
    // Iterate the list, freeing each node allocated on the heap.
    Node* current = list->head;
    while (current) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
    list->size = 0;
}

// Insert a new node at the front (head) of the list.
void list_push_front(List* list, int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (!node) {
        // Allocation failure: no change to list.
        fprintf(stderr, "malloc failed in list_push_front\n");
        return;
    }
    node->value = value;
    node->next = list->head;
    list->head = node;
    list->size++;
}

// Append a new node at the end (tail) of the list.
void list_push_back(List* list, int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (!node) {
        fprintf(stderr, "malloc failed in list_push_back\n");
        return;
    }
    node->value = value;
    node->next = NULL;

    if (list->head == NULL) {
        list->head = node;
    } else {
        Node* tail = list->head;
        while (tail->next) tail = tail->next;
        tail->next = node;
    }
    list->size++;
}

// Insert a new node at position 'index' (0..size). Returns false if out of range.
bool list_insert_at(List* list, size_t index, int value) {
    if (index > list->size) return false;
    if (index == 0) {
        list_push_front(list, value);
        return true;
    }
    Node* node = (Node*)malloc(sizeof(Node));
    if (!node) {
        fprintf(stderr, "malloc failed in list_insert_at\n");
        return false;
    }
    node->value = value;

    Node* prev = list->head;
    for (size_t i = 0; i < index - 1; ++i) prev = prev->next;
    node->next = prev->next;
    prev->next = node;
    list->size++;
    return true;
}

// Remove the node at position 'index' (0..size-1). Optionally returns removed value.
bool list_remove_at(List* list, size_t index, int* outValue) {
    if (index >= list->size) return false;

    Node* toRemove = NULL;
    if (index == 0) {
        toRemove = list->head;
        list->head = toRemove->next;
    } else {
        Node* prev = list->head;
        for (size_t i = 0; i < index - 1; ++i) prev = prev->next;
        toRemove = prev->next;
        prev->next = toRemove->next;
    }

    if (outValue) *outValue = toRemove->value;
    free(toRemove);
    list->size--;
    return true;
}

// Return the index of the first occurrence of 'value', or -1 if not found.
int list_find_first(const List* list, int value) {
    const Node* current = list->head;
    int index = 0;
    while (current) {
        if (current->value == value) return index;
        current = current->next;
        index++;
    }
    return -1;
}

// Return the number of elements currently in the list.
size_t list_size(const List* list) { return list->size; }

// Copy list contents into a newly allocated int array (caller must free).
int* list_to_array(const List* list) {
    if (list->size == 0) return NULL;
    int* arr = (int*)malloc(list->size * sizeof(int));
    if (!arr) {
        fprintf(stderr, "malloc failed in list_to_array\n");
        return NULL;
    }
    const Node* current = list->head;
    for (size_t i = 0; i < list->size; ++i) {
        arr[i] = current->value;
        current = current->next;
    }
    return arr;
}

// Print a human-readable representation of the list to stdout.
void list_print(const List* list) {
    const Node* current = list->head;
    printf("[size=%zu] ", list->size);
    while (current) {
        printf("%d", current->value);
        if (current->next) printf(" -> ");
        current = current->next;
    }
    printf("\n");
}
