# Makefile for 'set' module
#
# Kip Nilsson, CS50

OBJS = settest.o set.o ../lib/mem.o
LIBS = -lm

CFLAGS = -Wall -pedantic -std=c11 -ggdb -I../lib
CC = gcc
MAKE = make

settest: $(OBJS)
	$(CC) $(CFLAGS) $^ $(LIBS) -o $@

settest.o: set.h ../lib/mem.h
set.o: set.h ../lib/mem.h

.PHONY: test clean

test: settest
	./settest

clean:
	rm -rf *.dSYM
	rm -f *~ *.o
	rm -f settest
	rm -f core
