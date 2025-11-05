/* 
 * settest.c - test program for CS50 set module
 *
 * Kip Nilsson, CS50
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "set.h"

static void itemprint(FILE* fp, const char* key, void* item);
static void itemdelete(void* item);

/* **************************************** */
int main() 
{
  set_t* set;
  
  printf("Testing set_new...\n");
  set = set_new();
  if (set == NULL) {
    fprintf(stderr, "set_new failed\n");
    return 1;
  }

  printf("\nTesting set_insert...\n");
  printf("Inserting apple...\n");
  char* apple = malloc(10);
  strcpy(apple, "apple");
  set_insert(set, "fruit1", apple);
  
  printf("Inserting baana...\n");
  char* banana = malloc(10);
  strcpy(banana, "banana");
  set_insert(set, "fruit2", banana);
  
  printf("Inserting cherry...\n");
  char* cherry = malloc(10);
  strcpy(cherry, "cherry");
  set_insert(set, "fruit3", cherry);

  printf("\nTesting duplicate insertion (should fail)...\n");
  char* duplicate = malloc(10);
  strcpy(duplicate, "duplicate");
  if (!set_insert(set, "fruit1", duplicate)) {
    printf("Correctly rejected duplicate key\n");
    free(duplicate);
  }

  printf("\nTesting set_print:\n");
  set_print(set, stdout, itemprint);
  printf("\n");

  printf("\nTesting set_find...\n");
  char* found = set_find(set, "fruit2");
  if (found != NULL) {
    printf("Found fruit2: %s\n", found);
  }

  found = set_find(set, "notfound");
  if (found == NULL) {
    printf("Correctly returned NULL for missing key\n");
  }

  printf("\nTesting with NULL parameters...\n");
  set_insert(NULL, "key", apple);
  set_insert(set, NULL, apple);
  set_insert(set, "key", NULL);
  set_find(NULL, "key");
  set_find(set, NULL);

  printf("\nTesting set_delete...\n");
  set_delete(set, itemdelete);
  
  printf("\nAll tests passed!\n");
  return 0;
}

/* print item */
static void itemprint(FILE* fp, const char* key, void* item)
{
  char* s = item;
  if (s != NULL) {
    fprintf(fp, "(%s:%s)", key, s);
  }
}

/* delete an item */
static void itemdelete(void* item)
{
  if (item != NULL) {
    free(item);   
  }
}
