/*
 * dynarray.h
 * COMP 205 - Project 5: Dynamic Integer Library and Prime Sieve
 *
 * A growable int array (DynArray) and pointer-based array functions.
 * Definitions are in dynarray.cpp.
 *
 * const rule: a function that only reads the elements takes const int *
 * (or const DynArray *), so the compiler forbids it from changing them.
 */
#ifndef DYNARRAY_H
#define DYNARRAY_H

typedef struct {
    int *data;       /* dynamically allocated memory */
    int size;        /* number of elements in use */
    int capacity;    /* number of elements allocated */
} DynArray;

void da_init(DynArray *a, int capacity);
void da_push(DynArray *a, int value);          /* doubles capacity when full (realloc) */
int  da_get(const DynArray *a, int index);     /* error message when out of bounds */
void da_print(const int *begin, const int *end);
void da_reverse(int *begin, int *end);
void da_bubble_sort(int *arr, int n, int (*cmp)(int, int));
void swap(int *x, int *y);
int  da_sum(const int *arr, int n);
int *da_find(int *arr, int n, int key);        /* NULL if not found */
void da_free(DynArray *a);

/* comparison functions for da_bubble_sort */
int cmp_ascending(int a, int b);
int cmp_descending(int a, int b);

#endif /* DYNARRAY_H */
