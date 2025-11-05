/* 
 * hashtabletest.c - test program for CS50 hashtable module
 *
 * Kip Nilsson, CS50
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hashtable.h"

static void itemprint(FILE* fp, const char* key, void* item);
static void itemdelete(void* item);
static void itemcount(void* arg, const char* key, void* item);

/* **************************************** */
int main() 
{
  hashtable_t* ht;
  
  printf("Testing hashtable_new...\n");
  ht = hashtable_new(10);
  if (ht == NULL) {
    fprintf(stderr, "hashtable_new failed\n");
    return 1;
  }

  printf("\nTesting hashtable_insert...\n");
  printf("Inserting apple...\n");
  char* apple = malloc(10);
  strcpy(apple, "apple");
  hashtable_insert(ht, "fruit1", apple);
  
  printf("Inserting banana...\n");
  char* banana = malloc(10);
  strcpy(banana, "banana");
  hashtable_insert(ht, "fruit2", banana);
  
  printf("Inserting cherry...\n");
  char* cherry = malloc(10);
  strcpy(cherry, "cherry");
  hashtable_insert(ht, "fruit3", cherry);

  printf("Inserting more items...\n");
  char* date = malloc(10);
  strcpy(date, "date");
  hashtable_insert(ht, "fruit4", date);

  char* elderberry = malloc(15);
  strcpy(elderberry, "elderberry");
  hashtable_insert(ht, "fruit5", elderberry);

  printf("\nTesting duplicate insertion (should fail)...\n");
  char* duplicate = malloc(10);
  strcpy(duplicate, "duplicate");
  if (!hashtable_insert(ht, "fruit1", duplicate)) {
    printf("Correctly rejected duplicate key\n");
    free(duplicate);
  }

  printf("\nTesting hashtable_print:\n");
  hashtable_print(ht, stdout, itemprint);
  printf("\n");

  printf("\nTesting hashtable_find...\n");
  char* found = hashtable_find(ht, "fruit2");
  if (found != NULL) {
    printf("Found fruit2: %s\n", found);
  }

  found = hashtable_find(ht, "fruit5");
  if (found != NULL) {
    printf("Found fruit5: %s\n", found);
  }

  found = hashtable_find(ht, "notfound");
  if (found == NULL) {
    printf("Correctly returned NULL for missing key\n");
  }

  printf("\nTesting hashtable_iterate...\n");
  int count = 0;
  hashtable_iterate(ht, &count, itemcount);
  printf("Total items: %d\n", count);

  printf("\nTesting with NULL parameters...\n");
  hashtable_insert(NULL, "key", apple);
  hashtable_insert(ht, NULL, apple);
  hashtable_insert(ht, "key", NULL);
  hashtable_find(NULL, "key");
  hashtable_find(ht, NULL);

  printf("\nTesting hashtable_delete...\n");
  hashtable_delete(ht, itemdelete);
  
  printf("\nAll tests passed!\n");
  return 0;
}

/* print an item */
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

/* count items */
static void itemcount(void* arg, const char* key, void* item)
{
  int* count = arg;
  if (count != NULL && key != NULL && item != NULL) {
    (*count)++;
  }
}
