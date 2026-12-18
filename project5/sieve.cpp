/*
 * sieve.cpp
 * COMP 205 - Project 5: Dynamic Integer Library and Prime Sieve
 *
 * The sieve table is a char array allocated with new[] and released with
 * delete[]; the primes go into a DynArray (malloc/realloc/free).
 */
#include <cstdio>
#include <new>
#include "sieve.h"

/*
 * parse_limit - converts the command-line argument to an int. Only digits
 *               are accepted and the value must be in MIN_LIMIT..MAX_LIMIT;
 *               the digits are added one by one and the loop stops as soon
 *               as the value passes MAX_LIMIT, so it can never overflow.
 * Parameters: text  - the argument string (e.g. "1000000")
 *             limit - receives the value on success
 * Returns   : 1 if text is a valid limit, 0 otherwise
 */
int parse_limit(const char *text, int *limit)
{
    const char *p = text;
    long value = 0;

    if (*p == '\0')
        return 0;
    for (; *p != '\0'; p++) {
        if (*p < '0' || *p > '9')
            return 0;
        value = value * 10 + (*p - '0');
        if (value > MAX_LIMIT)
            return 0;
    }
    if (value < MIN_LIMIT)
        return 0;
    *limit = (int)value;
    return 1;
}

/*
 * sieve_primes - Sieve of Eratosthenes up to n. composite[k] is set to 1
 *                for every multiple k of a prime p, starting at p * p
 *                (smaller multiples were already crossed out by smaller
 *                primes). The numbers left at 0 are prime and are pushed
 *                into the DynArray. A realloc happened whenever da_push
 *                changed the capacity, so those changes are counted.
 * Parameters: n             - upper limit (MIN_LIMIT..MAX_LIMIT)
 *             primes        - DynArray to initialize and fill (the caller
 *                             must release it with da_free)
 *             realloc_count - receives the number of realloc calls
 * Returns   : 1 on success, 0 if the sieve table could not be allocated
 */
int sieve_primes(int n, DynArray *primes, int *realloc_count)
{
    char *composite;
    long i, j;
    int old_capacity;

    /* new (std::nothrow) returns NULL on failure instead of throwing an
       exception, so the result can be checked like the result of malloc */
    composite = new (std::nothrow) char[n + 1];
    if (composite == NULL) {
        fprintf(stderr, "Error: not enough memory for the sieve table (%d bytes).\n", n + 1);
        return 0;
    }

    for (i = 0; i <= n; i++)
        composite[i] = 0;
    for (i = 2; i * i <= n; i++) {
        if (!composite[i]) {
            for (j = i * i; j <= n; j += i)
                composite[j] = 1;
        }
    }

    da_init(primes, INITIAL_CAPACITY);
    *realloc_count = 0;
    for (i = 2; i <= n; i++) {
        if (!composite[i]) {
            old_capacity = primes->capacity;
            da_push(primes, (int)i);
            if (primes->capacity != old_capacity)
                (*realloc_count)++;
        }
    }

    delete[] composite;
    return 1;
}

/*
 * print_results - prints how many primes were found, the first and last
 *                 SHOW_COUNT primes (with da_print and pointer ranges) and
 *                 the number of realloc calls.
 * Parameters: primes        - the DynArray of primes (read only)
 *             n             - the upper limit that was used
 *             realloc_count - number of realloc calls made while filling it
 * Returns   : nothing
 */
void print_results(const DynArray *primes, int n, int realloc_count)
{
    const int *begin = primes->data;
    const int *end = primes->data + primes->size;

    printf("Found %d primes between 2 and %d.\n", primes->size, n);
    if (primes->size <= SHOW_COUNT) {
        printf("Primes  : ");
        da_print(begin, end);
    } else {
        printf("First %d: ", SHOW_COUNT);
        da_print(begin, begin + SHOW_COUNT);
        printf("Last %d : ", SHOW_COUNT);
        da_print(end - SHOW_COUNT, end);
    }
    printf("realloc calls: %d (initial capacity %d)\n", realloc_count, INITIAL_CAPACITY);
    printf("Memory: sieve table %d bytes (new[]), DynArray %d ints = %zu bytes (malloc/realloc)\n",
           n + 1, primes->capacity, (size_t)primes->capacity * sizeof(int));
}
