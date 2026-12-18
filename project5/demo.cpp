/*
 * demo.cpp
 * COMP 205 - Project 5: Dynamic Integer Library and Prime Sieve
 *
 * Every function here tests one part of the DynArray library or shows a
 * pointer concept. Each DynArray that is created is also freed, so the
 * whole test program runs without memory leaks under valgrind.
 */
#include <cstdio>
#include "dynarray.h"
#include "demo.h"

/*
 * print_title - prints a section heading.
 * Parameters: title - text of the heading
 * Returns   : nothing
 */
void print_title(const char *title)
{
    printf("\n==================== %s ====================\n", title);
}

/*
 * demo_growth - pushes 10 values into a DynArray that starts with capacity
 *               2 and prints size and capacity after every push, showing
 *               that the capacity doubles (2 -> 4 -> 8 -> 16) with realloc.
 * Parameters: none
 * Returns   : nothing
 */
void demo_growth(void)
{
    DynArray a;
    int value, old_capacity;

    print_title("da_init / da_push");
    da_init(&a, 2);
    printf("after da_init : size = %d, capacity = %d\n", a.size, a.capacity);

    for (value = 10; value <= 100; value += 10) {
        old_capacity = a.capacity;
        da_push(&a, value);
        printf("push %3d      : size = %2d, capacity = %2d%s\n", value, a.size, a.capacity,
               (a.capacity != old_capacity) ? "   <- full: realloc doubled the capacity" : "");
    }
    printf("contents      : ");
    da_print(a.data, a.data + a.size);
    da_free(&a);
    printf("after da_free : data = %p, size = %d, capacity = %d\n", (void *)a.data, a.size, a.capacity);
}

/*
 * demo_get - reads elements with da_get, including two indexes that are
 *            out of bounds (an error message is printed instead of reading
 *            memory that does not belong to the array).
 * Parameters: none
 * Returns   : nothing
 */
void demo_get(void)
{
    DynArray a;
    int i;

    print_title("da_get (bounds checking)");
    da_init(&a, 4);
    for (i = 1; i <= 5; i++)
        da_push(&a, i * i);
    printf("contents: ");
    da_print(a.data, a.data + a.size);

    printf("da_get(&a, 0) = %d\n", da_get(&a, 0));
    printf("da_get(&a, 4) = %d\n", da_get(&a, 4));
    fflush(stdout);
    printf("da_get(&a, 5) = %d   (returned after the error)\n", da_get(&a, 5));
    fflush(stdout);
    printf("da_get(&a, -1) = %d  (returned after the error)\n", da_get(&a, -1));
    da_free(&a);
}

/*
 * demo_sum_find - sums an array with da_sum and searches it with da_find;
 *                 the pointer returned by da_find is used to change the
 *                 element, and a missing key gives NULL.
 * Parameters: none
 * Returns   : nothing
 */
void demo_sum_find(void)
{
    DynArray a;
    int values[] = {7, 3, 9, 1, 5};
    int n = (int)(sizeof(values) / sizeof(values[0]));
    int *p, *found;

    print_title("da_sum / da_find");
    da_init(&a, 8);
    for (p = values; p < values + n; p++)
        da_push(&a, *p);
    printf("contents: ");
    da_print(a.data, a.data + a.size);
    printf("da_sum  = %d\n", da_sum(a.data, a.size));

    found = da_find(a.data, a.size, 9);
    if (found != NULL) {
        printf("da_find(9): found at index %td (found - a.data)\n", found - a.data);
        *found = 90;                          /* change the element through the pointer */
        printf("after *found = 90: ");
        da_print(a.data, a.data + a.size);
    }
    found = da_find(a.data, a.size, 42);
    printf("da_find(42): %s\n", (found == NULL) ? "NULL (not found)" : "found");
    da_free(&a);
}

/*
 * demo_sort - sorts the same values in increasing and in decreasing order
 *             by passing different comparison functions (function pointers)
 *             to da_bubble_sort.
 * Parameters: none
 * Returns   : nothing
 */
void demo_sort(void)
{
    DynArray a;
    int values[] = {42, -7, 15, 0, 99, 15, 3, -20};
    int n = (int)(sizeof(values) / sizeof(values[0]));
    int (*order)(int, int);                   /* pointer to a comparison function */
    int i;

    print_title("da_bubble_sort with function pointers");
    da_init(&a, 4);
    for (i = 0; i < n; i++)
        da_push(&a, *(values + i));
    printf("original  : ");
    da_print(a.data, a.data + a.size);

    order = cmp_ascending;
    da_bubble_sort(a.data, a.size, order);
    printf("ascending : ");
    da_print(a.data, a.data + a.size);

    order = cmp_descending;
    da_bubble_sort(a.data, a.size, order);
    printf("descending: ");
    da_print(a.data, a.data + a.size);
    da_free(&a);
}

/*
 * demo_reverse_swap - reverses a whole array and a part of it with
 *                     da_reverse (pointer ranges), and swaps two variables.
 * Parameters: none
 * Returns   : nothing
 */
void demo_reverse_swap(void)
{
    DynArray a;
    int i, x = 1, y = 2;

    print_title("da_reverse / swap");
    da_init(&a, 8);
    for (i = 1; i <= 8; i++)
        da_push(&a, i);
    printf("original              : ");
    da_print(a.data, a.data + a.size);

    da_reverse(a.data, a.data + a.size);
    printf("reversed              : ");
    da_print(a.data, a.data + a.size);

    da_reverse(a.data + 2, a.data + 6);       /* only elements 2..5 */
    printf("elements 2..5 reversed: ");
    da_print(a.data, a.data + a.size);
    da_free(&a);

    printf("before swap(&x, &y): x = %d, y = %d\n", x, y);
    swap(&x, &y);
    printf("after  swap(&x, &y): x = %d, y = %d\n", x, y);
}

/*
 * pointer_experiment - for int, double and char arrays, prints the address
 *                      p and p + 1 with %p and how many bytes p + 1 moves.
 *                      p + 1 always moves by sizeof(*p) bytes, i.e. to the
 *                      next element, not to the next byte.
 * Parameters: none
 * Returns   : nothing
 */
void pointer_experiment(void)
{
    int ia[3] = {10, 20, 30};
    double da[3] = {1.5, 2.5, 3.5};
    char ca[3] = {'a', 'b', 'c'};
    int *ip = ia;
    double *dp = da;
    char *cp = ca;

    print_title("pointer arithmetic experiment");
    printf("int   : sizeof = %zu, p = %p, p + 1 = %p -> moved %td bytes\n",
           sizeof(int), (void *)ip, (void *)(ip + 1), (const char *)(ip + 1) - (const char *)ip);
    printf("double: sizeof = %zu, p = %p, p + 1 = %p -> moved %td bytes\n",
           sizeof(double), (void *)dp, (void *)(dp + 1), (const char *)(dp + 1) - (const char *)dp);
    printf("char  : sizeof = %zu, p = %p, p + 1 = %p -> moved %td byte\n",
           sizeof(char), (void *)cp, (void *)(cp + 1), (const char *)(cp + 1) - (const char *)cp);
    printf("=> p + 1 moves by sizeof(element) bytes: the compiler scales the 1.\n\n");

    printf("Arrays and pointers:\n");
    printf("  ia == &ia[0]          : %s\n", (ia == &ia[0]) ? "true" : "false");
    printf("  *(ip + 1) = %d, ip[1] = %d, ia[1] = %d  (the same element)\n", *(ip + 1), ip[1], ia[1]);
    printf("  (ip + 2) - ip = %td elements, but %td bytes apart\n",
           (ip + 2) - ip, (const char *)(ip + 2) - (const char *)ip);
    printf("  sizeof(ia) = %zu (whole array), sizeof(ip) = %zu (only a pointer)\n",
           sizeof(ia), sizeof(ip));
}

/*
 * const_demo - shows the three ways of combining const with a pointer.
 *              The lines that the compiler rejects are kept as comments
 *              with the g++ error message.
 * Parameters: none
 * Returns   : nothing
 */
void const_demo(void)
{
    int x = 10;
    int y = 20;

    print_title("const and pointers");

    /* 1) pointer to const int: the int cannot be changed through p1,
          but p1 can point somewhere else */
    const int *p1 = &x;
    /* *p1 = 11;     error: assignment of read-only location '* p1' */
    p1 = &y;
    printf("const int *p1       : p1 = &y is allowed     -> *p1 = %d\n", *p1);

    /* 2) const pointer to int: p2 always points to x, but x can be changed */
    int *const p2 = &x;
    *p2 = 11;
    /* p2 = &y;      error: assignment of read-only variable 'p2' */
    printf("int *const p2       : *p2 = 11 is allowed    -> x = %d\n", x);

    /* 3) const pointer to const int: neither can be changed */
    const int *const p3 = &x;
    /* *p3 = 12;     error: assignment of read-only location '*(const int*)p3' */
    /* p3 = &y;      error: assignment of read-only variable 'p3' */
    printf("const int *const p3 : nothing can change     -> *p3 = %d\n", *p3);

    printf("Read the declaration from right to left:\n"
           "  int *const p2       -> p2 is a const pointer to an int\n"
           "  const int *p1       -> p1 is a pointer to an int that is const\n");
}
