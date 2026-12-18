/*
 * sieve.h
 * COMP 205 - Project 5: Dynamic Integer Library and Prime Sieve
 *
 * Sieve of Eratosthenes that collects the primes in a DynArray.
 * Definitions are in sieve.cpp.
 */
#ifndef SIEVE_H
#define SIEVE_H

#include "dynarray.h"

const int MIN_LIMIT = 2;
const int MAX_LIMIT = 100000000;     /* 100 million: the sieve needs about 100 MB */
const int INITIAL_CAPACITY = 8;
const int SHOW_COUNT = 10;           /* how many primes to print at each end */

int parse_limit(const char *text, int *limit);
int sieve_primes(int n, DynArray *primes, int *realloc_count);
void print_results(const DynArray *primes, int n, int realloc_count);

#endif /* SIEVE_H */
