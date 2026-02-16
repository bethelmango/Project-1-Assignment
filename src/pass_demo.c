#include "pass_demo.h"

void set_to_zero_by_value(int x) {
    // Only the local copy is modified; caller's variable is unchanged.
    x = 0;
}

void set_to_zero_by_address(int* x) {
    // Dereferencing the pointer lets us modify the caller's variable.
    if (x) *x = 0;
}

void swap_by_value(int a, int b) {
    // This swap happens on local copies; caller's values won't change.
    int tmp = a;
    a = b;
    b = tmp;
    (void)a; // suppress unused-variable warnings in release builds
    (void)b;
}

void swap_by_address(int* a, int* b) {
    if (!a || !b) return;
    int tmp = *a;
    *a = *b;
    *b = tmp;
}
