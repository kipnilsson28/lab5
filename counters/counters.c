/* 
 * counters.c - CS50 'counters' module
 *
 * from counters.h file- has descriptions.
 *
 * Kip Nilsson, CS50
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "counters.h"
#include "../lib/mem.h"

/**************** local types ****************/
typedef struct countersnode {
  int key;
  int count;
  struct countersnode* next;
} countersnode_t;

/**************** global types ****************/
typedef struct counters {
  struct countersnode* head;
} counters_t;

/**************** functions ****************/

counters_t*
counters_new(void)
{
  counters_t* ctrs = mem_malloc(sizeof(counters_t));

  if (ctrs == NULL) {
    return NULL;
  } else {
    ctrs->head = NULL;
    return ctrs;
  }
}

/**************** counters_add() ****************/
int
counters_add(counters_t* ctrs, const int key)
{
  if (ctrs == NULL || key < 0) {
    return 0;
  }

  // look for the key
  for (countersnode_t* node = ctrs->head; node != NULL; node = node->next) {
    if (node->key == key) {
      node->count++;
      return node->count;
    }
  }

  // key not found, create new node
  countersnode_t* new = mem_malloc(sizeof(countersnode_t));
  if (new != NULL) {
    new->key = key;
    new->count = 1;
    new->next = ctrs->head;
    ctrs->head = new;
    return 1;
  }
  return 0;
}

/**************** counters_get() ****************/
int
counters_get(counters_t* ctrs, const int key)
{
  if (ctrs == NULL || key < 0) {
    return 0;
  }

  for (countersnode_t* node = ctrs->head; node != NULL; node = node->next) {
    if (node->key == key) {
      return node->count;
    }
  }
  return 0;
}

/**************** counters_set() ****************/
bool
counters_set(counters_t* ctrs, const int key, const int count)
{
  if (ctrs == NULL || key < 0 || count < 0) {
    return false;
  }

  // look for the key
  for (countersnode_t* node = ctrs->head; node != NULL; node = node->next) {
    if (node->key == key) {
      node->count = count;
      return true;
    }
  }

  // key not found, create new node
  countersnode_t* new = mem_malloc(sizeof(countersnode_t));
  if (new != NULL) {
    new->key = key;
    new->count = count;
    new->next = ctrs->head;
    ctrs->head = new;
    return true;
  }
  return false;
}

/**************** counters_print() ****************/
void
counters_print(counters_t* ctrs, FILE* fp)
{
  if (fp != NULL) {
    if (ctrs != NULL) {
      fputc('{', fp);
      for (countersnode_t* node = ctrs->head; node != NULL; node = node->next) {
        fprintf(fp, "%d=%d", node->key, node->count);
        if (node->next != NULL) {
          fputc(',', fp);
        }
      }
      fputc('}', fp);
    } else {
      fputs("(null)", fp);
    }
  }
}

/**************** counters_iterate() ****************/
void
counters_iterate(counters_t* ctrs, void* arg,
                 void (*itemfunc)(void* arg, const int key, const int count))
{
  if (ctrs != NULL && itemfunc != NULL) {
    for (countersnode_t* node = ctrs->head; node != NULL; node = node->next) {
      (*itemfunc)(arg, node->key, node->count);
    }
  }
}

/**************** counters_delete() ****************/
void
counters_delete(counters_t* ctrs)
{
  if (ctrs != NULL) {
    for (countersnode_t* node = ctrs->head; node != NULL; ) {
      countersnode_t* next = node->next;
      mem_free(node);
      node = next;
    }
    mem_free(ctrs);
  }
}
