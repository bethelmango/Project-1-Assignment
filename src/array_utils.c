#include "array_utils.h"
#include <stdio.h>

int sum_array(const int* arr, size_t n) {
    int sum = 0;
    // Pointer-style traversal to emphasize pointer arithmetic
    const int* p = arr;
    for (size_t i = 0; i < n; ++i) {
        sum += *(p + i);
    }
    return sum;
}

void increment_all(int* arr, size_t n) {
    int* p = arr;
    for (size_t i = 0; i < n; ++i) {
        *(p + i) = *(p + i) + 1;
    }
}

void print_array(const int* arr, size_t n) {
    printf("[");
    for (size_t i = 0; i < n; ++i) {
        printf("%d", arr[i]);
        if (i + 1 < n) printf(", ");
    }
    printf("]\n");
}
