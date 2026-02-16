#include <stdio.h>
#include <stdlib.h>

#include "list.h"
#include "array_utils.h"
#include "pass_demo.h"

int main(void) {
    printf("== Linked List Demo ==\n");
    List list;
    list_init(&list); // stack-allocated List; nodes will be heap-allocated

    list_push_back(&list, 10);
    list_push_back(&list, 20);
    list_push_front(&list, 5);
    list_insert_at(&list, 2, 15); // [5, 10, 15, 20]

    list_print(&list);

    int removed = -1;
    if (list_remove_at(&list, 1, &removed)) {
        printf("Removed value at index 1: %d\n", removed); // [5, 15, 20]
    }
    list_print(&list);

    int index = list_find_first(&list, 15);
    printf("Index of 15: %d\n", index);

    // Copy list into a heap-allocated array; demonstrate array utilities
    int* arr = list_to_array(&list);
    size_t n = list_size(&list);
    if (arr) {
        printf("Array from list: ");
        print_array(arr, n);
        printf("Sum: %d\n", sum_array(arr, n));

        increment_all(arr, n);
        printf("After increment: ");
        print_array(arr, n);

        free(arr); // manual memory management of the array
    }

    // Pass-by-value vs pass-by-address demonstrations
    printf("\n== Pass Semantics Demo ==\n");
    int v = 42;
    printf("Before set_to_zero_by_value: v=%d\n", v);
    set_to_zero_by_value(v);
    printf("After set_to_zero_by_value: v=%d (unchanged)\n", v);

    printf("Before set_to_zero_by_address: v=%d\n", v);
    set_to_zero_by_address(&v);
    printf("After set_to_zero_by_address: v=%d (modified)\n", v);

    int a = 1, b = 2;
    printf("Before swap_by_value: a=%d, b=%d\n", a, b);
    swap_by_value(a, b);
    printf("After swap_by_value: a=%d, b=%d (unchanged)\n", a, b);

    printf("Before swap_by_address: a=%d, b=%d\n", a, b);
    swap_by_address(&a, &b);
    printf("After swap_by_address: a=%d, b=%d (swapped)\n", a, b);

    // Cleanup: free all nodes
    list_clear(&list);

    return 0;
}
