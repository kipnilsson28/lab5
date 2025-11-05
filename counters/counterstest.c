/* 
 * counterstest.c - test program for CS50 counters module
 *
 * Kip Nilsson, CS50
 */

#include <stdio.h>
#include <stdlib.h>
#include "counters.h"

static void itemcount(void* arg, const int key, const int count);

/* **************************************** */
int main() 
{
  counters_t* ctrs;
  
  printf("Testing counters_new...\n");
  ctrs = counters_new();
  if (ctrs == NULL) {
    fprintf(stderr, "counters_new failed\n");
    return 1;
  }

  printf("\nTesting counters_add...\n");
  printf("Adding key 1: count = %d\n", counters_add(ctrs, 1));
  printf("Adding key 1 again: count = %d\n", counters_add(ctrs, 1));
  printf("Adding key 3: count = %d\n", counters_add(ctrs, 3));
  printf("Adding key 2: count = %d\n", counters_add(ctrs, 2));
  printf("Adding key 3 again: count = %d\n", counters_add(ctrs, 3));

  printf("\nTesting counters_print:\n");
  counters_print(ctrs, stdout);
  printf("\n");

  printf("\nTesting counters_get...\n");
  printf("Count for key 1: %d\n", counters_get(ctrs, 1));
  printf("Count for key 3: %d\n", counters_get(ctrs, 3));
  printf("Count for key 5 (nonexistent): %d\n", counters_get(ctrs, 5));

  printf("\nTesting counters_set...\n");
  counters_set(ctrs, 1, 10);
  printf("Set key 1 to 10\n");
  counters_set(ctrs, 5, 7);
  printf("Set key 5 to 7\n");
  
  printf("\nAfter setting:\n");
  counters_print(ctrs, stdout);
  printf("\n");

  printf("\nTesting counters_iterate...\n");
  int total = 0;
  counters_iterate(ctrs, &total, itemcount);
  printf("Total count: %d\n", total);

  printf("\nTesting with NULL parameters...\n");
  counters_add(NULL, 1);
  counters_add(ctrs, -1);
  counters_get(NULL, 1);
  counters_get(ctrs, -1);

  printf("\nTesting counters_delete...\n");
  counters_delete(ctrs);
  
  printf("\nAll tests passed!\n");
  return 0;
}

/* count the counters in the table */
static void itemcount(void* arg, const int key, const int count)
{
  int* total = arg;
  if (total != NULL && count > 0) {
    (*total) += count;
  }
}
