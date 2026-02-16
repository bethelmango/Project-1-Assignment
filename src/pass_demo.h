// Functions to illustrate pass-by-value vs pass-by-address (reference-like)
#ifndef PASS_DEMO_H
#define PASS_DEMO_H

// Attempts to set x to zero using pass-by-value (no effect on caller).
void set_to_zero_by_value(int x);

// Sets *x to zero using pass-by-address (affects caller's variable).
void set_to_zero_by_address(int* x);

// Attempts to swap using pass-by-value (no effect on caller).
void swap_by_value(int a, int b);

// Swaps two integers using pass-by-address.
void swap_by_address(int* a, int* b);

#endif // PASS_DEMO_H
