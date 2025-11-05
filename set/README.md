# CS50 Lab 5 - Set
## Kip Nilsson, CS50

### Compilation

To compile, run `make`.
To test, run `make test`.
To clean, run `make clean`.

### Implementation

The set is a linked list where each node has a key and an item. 
When you insert, it checks if the key already exists. If it does, it returns false. Otherwise it adds a new node at the head.

### Testing
The test program creates a set, adds some items, tries to add duplicates, finds items, and then deletes everything. See `testing.out` for results.
