# CS50 Lab 5 - Hashtable
## Kip Nilsson, CS50

### Compilation

To compile, run `make`.
To test, run `make test`.
To clean, run `make clean`.

### Implementation

The hashtable is an array of sets. When you insert, it uses the hash function to pick which set to put the item in. This makes it faster than a regular set for lots of items.

### Testing

The test program creates a hashtable, adds items, finds items, tries duplicates, and deletes everything. See `testing.out` for results.
