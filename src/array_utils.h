// Array utilities demonstrating pointer arithmetic and array usage.
#ifndef ARRAY_UTILS_H
#define ARRAY_UTILS_H

#include <stddef.h>

// Sum elements of an int array (const pointer — read-only view).
int sum_array(const int* arr, size_t n);

// Increment all elements in-place (non-const pointer — writable view).
void increment_all(int* arr, size_t n);

// Print array contents (for demonstration/testing).
void print_array(const int* arr, size_t n);

#endif // ARRAY_UTILS_H
