/*
 * datest.cpp
 * COMP 205 - Project 5: Dynamic Integer Library and Prime Sieve
 *
 * Usage: ./datest
 * Runs all tests of the DynArray library, the pointer experiment and the
 * const examples, one after another.
 */
#include <cstdio>
#include "demo.h"

/*
 * main - runs every demonstration in demo.cpp.
 * Parameters: none
 * Returns   : 0
 */
int main(void)
{
    demo_growth();
    demo_get();
    demo_sum_find();
    demo_sort();
    demo_reverse_swap();
    pointer_experiment();
    const_demo();
    printf("\nAll tests finished.\n");
    return 0;
}
