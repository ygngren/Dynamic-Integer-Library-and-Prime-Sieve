/*
 * dynarray.cpp
 * COMP 205 - Project 5: Dynamic Integer Library and Prime Sieve
 *
 * Definitions of the functions declared in dynarray.h. Square brackets
 * are not used anywhere in this file: every array is traversed with
 * pointer arithmetic (*(p + i), p++, end - begin).
 *
 * Memory of a DynArray is managed with malloc / realloc / free only
 * (never mixed with new / delete).
 */
#include <cstdio>
#include <cstdlib>
#include <climits>
#include "dynarray.h"

/*
 * da_init - allocates memory for `capacity` ints with malloc and makes the
 *           array empty. If malloc returns NULL the program stops with a
 *           clear message.
 * Parameters: a        - address of the DynArray to initialize
 *             capacity - initial number of elements (values < 1 become 1)
 * Returns   : nothing
 */
void da_init(DynArray *a, int capacity)
{
    if (capacity < 1)
        capacity = 1;

    a->data = (int *)malloc((size_t)capacity * sizeof(int));
    if (a->data == NULL) {
        fprintf(stderr, "Error: malloc could not allocate %zu bytes. Exiting.\n",
                (size_t)capacity * sizeof(int));
        exit(EXIT_FAILURE);
    }
    a->size = 0;
    a->capacity = capacity;
}

/*
 * da_push - appends a value at the end. When the array is full, its
 *           capacity is doubled with realloc (realloc keeps the old values).
 *           The result of realloc is stored in a temporary pointer first:
 *           if it returned NULL, the old block is still valid and is freed
 *           before the program stops with a clear message.
 * Parameters: a     - address of the DynArray
 *             value - value to append
 * Returns   : nothing
 */
void da_push(DynArray *a, int value)
{
    int *bigger;
    int new_capacity;

    if (a->size == a->capacity) {
        if (a->capacity > INT_MAX / 2) {
            fprintf(stderr, "Error: DynArray cannot grow beyond %d elements. Exiting.\n", a->capacity);
            da_free(a);
            exit(EXIT_FAILURE);
        }
        new_capacity = a->capacity * 2;
        bigger = (int *)realloc(a->data, (size_t)new_capacity * sizeof(int));
        if (bigger == NULL) {
            fprintf(stderr, "Error: realloc could not allocate %zu bytes. Exiting.\n",
                    (size_t)new_capacity * sizeof(int));
            da_free(a);
            exit(EXIT_FAILURE);
        }
        a->data = bigger;
        a->capacity = new_capacity;
    }
    *(a->data + a->size) = value;
    a->size++;
}

/*
 * da_get - returns the element at a given index after a bounds check.
 * Parameters: a     - the DynArray (read only, so a pointer to const)
 *             index - position, 0 .. size - 1
 * Returns   : the element, or 0 (with an error message on stderr) when the
 *             index is out of bounds
 */
int da_get(const DynArray *a, int index)
{
    if (index < 0 || index >= a->size) {
        if (a->size == 0)
            fprintf(stderr, "Error: index %d is out of bounds (the array is empty).\n", index);
        else
            fprintf(stderr, "Error: index %d is out of bounds (valid: 0..%d).\n", index, a->size - 1);
        return 0;
    }
    return *(a->data + index);
}

/*
 * da_print - prints the elements from begin up to (not including) end,
 *            separated by spaces, using only a moving pointer.
 * Parameters: begin - pointer to the first element (elements not modified)
 *             end   - pointer just past the last element
 * Returns   : nothing
 */
void da_print(const int *begin, const int *end)
{
    const int *p;

    for (p = begin; p < end; p++) {
        if (p != begin)
            putchar(' ');
        printf("%d", *p);
    }
    putchar('\n');
}

/*
 * da_reverse - reverses the elements between begin and end in place: one
 *              pointer moves forward from the start, one backward from the
 *              end, and their targets are swapped until they meet.
 * Parameters: begin - pointer to the first element
 *             end   - pointer just past the last element
 * Returns   : nothing
 */
void da_reverse(int *begin, int *end)
{
    int *left = begin;
    int *right;

    if (end - begin < 2)          /* 0 or 1 element: nothing to do */
        return;
    right = end - 1;
    while (left < right) {
        swap(left, right);
        left++;
        right--;
    }
}

/*
 * da_bubble_sort - the pass-by-reference bubble sort from class: neighbours
 *                  are compared with the cmp function and swapped through
 *                  their addresses. Passing cmp_ascending or cmp_descending
 *                  (function pointers) chooses the order. Stops early when
 *                  a pass makes no swap.
 * Parameters: arr - pointer to the first element
 *             n   - number of elements
 *             cmp - comparison function: returns > 0 when its first
 *                   argument must come after the second
 * Returns   : nothing
 */
void da_bubble_sort(int *arr, int n, int (*cmp)(int, int))
{
    int pass, j, swapped;

    for (pass = 0; pass < n - 1; pass++) {
        swapped = 0;
        for (j = 0; j < n - 1 - pass; j++) {
            if (cmp(*(arr + j), *(arr + j + 1)) > 0) {
                swap(arr + j, arr + j + 1);
                swapped = 1;
            }
        }
        if (!swapped)
            break;
    }
}

/*
 * swap - exchanges two ints through their addresses (pass by reference
 *        with pointers), so the caller's variables really change.
 * Parameters: x, y - addresses of the two ints
 * Returns   : nothing
 */
void swap(int *x, int *y)
{
    int tmp = *x;
    *x = *y;
    *y = tmp;
}

/*
 * da_sum - adds n elements, walking with a pointer up to arr + n. The total
 *          is collected in a long long; if it does not fit in an int, an
 *          error is printed and the nearest int limit is returned.
 * Parameters: arr - pointer to the first element (elements not modified)
 *             n   - number of elements
 * Returns   : the sum of the elements
 */
int da_sum(const int *arr, int n)
{
    const int *p;
    const int *end = arr + n;
    long long total = 0;

    for (p = arr; p < end; p++)
        total += *p;

    if (total > INT_MAX || total < INT_MIN) {
        fprintf(stderr, "Error: the sum %lld does not fit in an int.\n", total);
        return (total > 0) ? INT_MAX : INT_MIN;
    }
    return (int)total;
}

/*
 * da_find - linear search with a pointer. The parameter is int * (not
 *           const int *) because the returned pointer may be used by the
 *           caller to change the element that was found.
 * Parameters: arr - pointer to the first element
 *             n   - number of elements
 *             key - value to look for
 * Returns   : pointer to the first element equal to key, or NULL
 */
int *da_find(int *arr, int n, int key)
{
    int *p;
    int *end = arr + n;

    for (p = arr; p < end; p++) {
        if (*p == key)
            return p;
    }
    return NULL;
}

/*
 * da_free - releases the memory of a DynArray with free and resets it, so
 *           that a second da_free or a use after free is harmless.
 * Parameters: a - address of the DynArray
 * Returns   : nothing
 */
void da_free(DynArray *a)
{
    free(a->data);
    a->data = NULL;
    a->size = 0;
    a->capacity = 0;
}

/*
 * cmp_ascending - comparison for an increasing order.
 * Parameters: a, b - the two values
 * Returns   : > 0 if a > b (a must come after b), 0 if equal, < 0 otherwise
 */
int cmp_ascending(int a, int b)
{
    return (a > b) - (a < b);
}

/*
 * cmp_descending - comparison for a decreasing order.
 * Parameters: a, b - the two values
 * Returns   : > 0 if a < b (a must come after b), 0 if equal, < 0 otherwise
 */
int cmp_descending(int a, int b)
{
    return (a < b) - (a > b);
}
