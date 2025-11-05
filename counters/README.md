# CS50 Lab 5 - Counters
## Kip Nilsson, CS50

### Compilation

To compile, run `make`.
To test, run `make test`.
To clean, run `make clean`.

### Implementation

The counters is a linked list where each node has a key and a count. 
When you add a key, if it exists the count goes up by 1. If it doesn't exist, it creates a new node with count 1.

### Testing

The test program creates counters, adds keys multiple times, gets counts, sets counts, and deletes everything. See `testing.out` for results.
