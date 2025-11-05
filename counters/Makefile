# Makefile for 'counters' module
#
# Kip Nilsson, CS50

OBJS = counterstest.o counters.o ../lib/mem.o
LIBS = -lm

CFLAGS = -Wall -pedantic -std=c11 -ggdb -I../lib
CC = gcc
MAKE = make

counterstest: $(OBJS)
	$(CC) $(CFLAGS) $^ $(LIBS) -o $@

counterstest.o: counters.h ../lib/mem.h
counters.o: counters.h ../lib/mem.h

.PHONY: test clean

test: counterstest
	./counterstest

clean:
	rm -rf *.dSYM
	rm -f *~ *.o
	rm -f counterstest
	rm -f core
