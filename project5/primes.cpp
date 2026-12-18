/*
 * primes.cpp
 * COMP 205 - Project 5: Dynamic Integer Library and Prime Sieve
 *
 * Usage: ./primes <N>      e.g. ./primes 1000000
 * Finds all primes up to N with the Sieve of Eratosthenes and stores them
 * in a DynArray. All memory is released before the program ends.
 */
#include <cstdio>
#include "dynarray.h"
#include "sieve.h"

/*
 * main - checks the argument, runs the sieve, prints the results and frees
 *        the DynArray.
 * Parameters: argc, argv - command-line arguments (argv[1] = N)
 * Returns   : 0 on success, 1 on wrong usage or when memory runs out
 */
int main(int argc, char *argv[])
{
    DynArray primes;
    int n, realloc_count;

    if (argc != 2 || !parse_limit(argv[1], &n)) {
        if (argc == 2)
            fprintf(stderr, "Error: '%s' is not a whole number between %d and %d.\n",
                    argv[1], MIN_LIMIT, MAX_LIMIT);
        fprintf(stderr, "Usage: %s <N>   (N = %d .. %d)\n", argv[0], MIN_LIMIT, MAX_LIMIT);
        fprintf(stderr, "Example: %s 1000000\n", argv[0]);
        return 1;
    }

    if (!sieve_primes(n, &primes, &realloc_count))
        return 1;

    print_results(&primes, n, realloc_count);
    da_free(&primes);
    return 0;
}
