# Makefile for 'hashtable' module
#
# Kip Nilsson, CS50

OBJS = hashtabletest.o hashtable.o hash.o ../set/set.o ../lib/mem.o
LIBS = -lm

CFLAGS = -Wall -pedantic -std=c11 -ggdb -I../lib -I../set
CC = gcc
MAKE = make

hashtabletest: $(OBJS)
	$(CC) $(CFLAGS) $^ $(LIBS) -o $@

hashtabletest.o: hashtable.h ../lib/mem.h
hashtable.o: hashtable.h hash.h ../set/set.h ../lib/mem.h
hash.o: hash.h

.PHONY: test clean

test: hashtabletest
	./hashtabletest

clean:
	rm -rf *.dSYM
	rm -f *~ *.o
	rm -f hashtabletest
	rm -f core
