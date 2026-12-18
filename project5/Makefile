# COMP 205 - Project 5: Dynamic Integer Library and Prime Sieve
#   make        -> builds ./primes (prime sieve) and ./datest (library tests)
#   make clean  -> removes object files and the executables
#
#   ./primes 1000000
#   valgrind --leak-check=full ./primes 1000000

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

all: primes datest

primes: primes.o sieve.o dynarray.o
	$(CXX) $(CXXFLAGS) -o primes primes.o sieve.o dynarray.o

datest: datest.o demo.o dynarray.o
	$(CXX) $(CXXFLAGS) -o datest datest.o demo.o dynarray.o

primes.o: primes.cpp dynarray.h sieve.h
	$(CXX) $(CXXFLAGS) -c primes.cpp

sieve.o: sieve.cpp sieve.h dynarray.h
	$(CXX) $(CXXFLAGS) -c sieve.cpp

datest.o: datest.cpp demo.h
	$(CXX) $(CXXFLAGS) -c datest.cpp

demo.o: demo.cpp demo.h dynarray.h
	$(CXX) $(CXXFLAGS) -c demo.cpp

dynarray.o: dynarray.cpp dynarray.h
	$(CXX) $(CXXFLAGS) -c dynarray.cpp

clean:
	rm -f primes.o sieve.o datest.o demo.o dynarray.o primes datest

.PHONY: all clean
