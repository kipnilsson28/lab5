/* 
 * hashtable.c - CS50 'hashtable' module
 *
 * see  hashtable.h for item description 
 *
 * Kip Nilsson, CS50
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "hashtable.h"
#include "hash.h"
#include "../set/set.h"
#include "../lib/mem.h"

/**************** global types ****************/
typedef struct hashtable {
  int num_slots;
  struct set** table;
} hashtable_t;

/****** functions **********/
/**** hashtable_new(***********/
hashtable_t*
hashtable_new(const int num_slots)
{
  if (num_slots <= 0) {
    return NULL;
  }

  hashtable_t* ht = mem_malloc(sizeof(hashtable_t));
  if (ht == NULL) {
    return NULL;
  }

  ht->num_slots = num_slots;
  ht->table = mem_malloc(num_slots * sizeof(set_t*));
  
  if (ht->table == NULL) {
    mem_free(ht);
    return NULL;
  }

  // initialize all slots to NULL
  for (int i = 0; i < num_slots; i++) {
    ht->table[i] = set_new();
    if (ht->table[i] == NULL) {
      // cleanup on failure
      for (int j = 0; j < i; j++) {
        set_delete(ht->table[j], NULL);
      }
      mem_free(ht->table);
      mem_free(ht);
      return NULL;
    }
  }

  return ht;
}

/**************** hashtable_insert() ****************/
bool
hashtable_insert(hashtable_t* ht, const char* key, void* item)
{
  if (ht == NULL || key == NULL || item == NULL) {
    return false;
  }

  int slot = hash_jenkins(key, ht->num_slots);
  return set_insert(ht->table[slot], key, item);
}

/**************** hashtable_find() ****************/
void*
hashtable_find(hashtable_t* ht, const char* key)
{
  if (ht == NULL || key == NULL) {
    return NULL;
  }

  int slot = hash_jenkins(key, ht->num_slots);
  return set_find(ht->table[slot], key);
}

/**************** hashtable_print() ****************/
void
hashtable_print(hashtable_t* ht, FILE* fp,
                void (*itemprint)(FILE* fp, const char* key, void* item))
{
  if (fp != NULL) {
    if (ht != NULL) {
      for (int i = 0; i < ht->num_slots; i++) {
        fprintf(fp, "%d: ", i);
        if (ht->table[i] != NULL) {
          set_print(ht->table[i], fp, itemprint);
        }
        fputc('\n', fp);
      }
    } else {
      fputs("(null)\n", fp);
    }
  }
}

/**************** hashtable_iterate() ****************/
void
hashtable_iterate(hashtable_t* ht, void* arg,
                  void (*itemfunc)(void* arg, const char* key, void* item))
{
  if (ht != NULL && itemfunc != NULL) {
    for (int i = 0; i < ht->num_slots; i++) {
      if (ht->table[i] != NULL) {
        set_iterate(ht->table[i], arg, itemfunc);
      }
    }
  }
}

/**************** hashtable_delete() ****************/
void
hashtable_delete(hashtable_t* ht, void (*itemdelete)(void* item))
{
  if (ht != NULL) {
    for (int i = 0; i < ht->num_slots; i++) {
      if (ht->table[i] != NULL) {
        set_delete(ht->table[i], itemdelete);
      }
    }
    mem_free(ht->table);
    mem_free(ht);
  }
}
