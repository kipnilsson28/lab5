/* 
 * set.c - CS50 'set' module
 *
 * functions from set.h
 *
 * Kip Nilsson, CS50
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "set.h"
#include "../lib/mem.h"

/**************** local types ****************/
typedef struct setnode {
  char* key;
  void* item;
  struct setnode* next;
} setnode_t;

/**************** global types ****************/
typedef struct set {
  struct setnode* head;
} set_t;

/**************** functions ****************/

/**************** set_new() ****************/
set_t*
set_new(void)
{
  set_t* set = mem_malloc(sizeof(set_t));

  if (set == NULL) {
    return NULL;
  } else {
    set->head = NULL;
    return set;
  }
}

/**************** set_insert() ****************/
bool
set_insert(set_t* set, const char* key, void* item)
{
  if (set != NULL && key != NULL && item != NULL) {
    // check if key already exists
    for (setnode_t* node = set->head; node != NULL; node = node->next) {
      if (strcmp(node->key, key) == 0) {
        return false;
      }
    }

    // create new node
    setnode_t* new = mem_malloc(sizeof(setnode_t));
    if (new != NULL) {
      new->key = mem_malloc(strlen(key) + 1);
      if (new->key != NULL) {
        strcpy(new->key, key);
        new->item = item;
        new->next = set->head;
        set->head = new;
        return true;
      } else {
        mem_free(new);
        return false;
      }
    }
  }
  return false;
}

/**************** set_find() ****************/
void*
set_find(set_t* set, const char* key)
{
  if (set == NULL || key == NULL) {
    return NULL;
  }

  for (setnode_t* node = set->head; node != NULL; node = node->next) {
    if (strcmp(node->key, key) == 0) {
      return node->item;
    }
  }
  return NULL;
}

/**************** set_print() ****************/
void
set_print(set_t* set, FILE* fp,
          void (*itemprint)(FILE* fp, const char* key, void* item))
{
  if (fp != NULL) {
    if (set != NULL) {
      fputc('{', fp);
      for (setnode_t* node = set->head; node != NULL; node = node->next) {
        if (itemprint != NULL) {
          (*itemprint)(fp, node->key, node->item);
          fputc(',', fp);
        }
      }
      fputc('}', fp);
    } else {
      fputs("(null)", fp);
    }
  }
}

/**************** set_iterate() ****************/
void
set_iterate(set_t* set, void* arg,
            void (*itemfunc)(void* arg, const char* key, void* item))
{
  if (set != NULL && itemfunc != NULL) {
    for (setnode_t* node = set->head; node != NULL; node = node->next) {
      (*itemfunc)(arg, node->key, node->item);
    }
  }
}

/**************** set_delete() ****************/
void
set_delete(set_t* set, void (*itemdelete)(void* item))
{
  if (set != NULL) {
    for (setnode_t* node = set->head; node != NULL; ) {
      if (itemdelete != NULL) {
        (*itemdelete)(node->item);
      }
      setnode_t* next = node->next;
      mem_free(node->key);
      mem_free(node);
      node = next;
    }
    mem_free(set);
  }
}
