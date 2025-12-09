/*
 * Copyright (c) 2024 Bucknell University
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation;
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 *
 * Author: L. Felipe Perrone (perrone@bucknell.edu)
 */

#include <stdlib.h>
#include <stdio.h>

#include "snode.h"
#include "slist.h"

#define ABNORMAL_TERMINATION -1

// Internal pointer used for iterating through the list
struct snode *slist_curr;

struct slist *
slist_create() {
  struct slist *list;
  list = malloc(sizeof(struct slist));
  return(list);  
}

struct snode *
slist_front(struct slist *l) {
  return(l->front);
}

struct snode *
slist_back(struct slist *l) {
  return(l->back);
}

void 
slist_add_front(struct slist *l, void *ptr) {

  struct snode *node;
  
  if (l == NULL) {
    printf("trying to add to unintialized list\n");
    exit(ABNORMAL_TERMINATION);
  }

  node = snode_create();
  snode_setdata(node,ptr);
    
  if (l->front == NULL) {
    // edge case: adding to empty list
    l->front = l->back = node;
    l->counter = 1;
  } else {
    // adding at back of non-empty list
    node->next = l->front;
    l->front = node;
    l->counter++;
  }
}

void 
slist_add_back(struct slist *l, void *ptr) {

  struct snode *node;

  if (l == NULL) {
    printf("trying to add to unintialized list\n");
    exit(ABNORMAL_TERMINATION);
  }

  node = snode_create();
  snode_setdata(node, ptr);
  
  if (l->front == NULL) {
    // edge case: adding to empty list                                                                     
    l->front = l->back = node;
    l->counter = 1;
  } else {
    // adding at back of non-empty list                                                                    
    node->next = NULL;
    l->back->next = node;
    l->back = node;
    l->counter++;
  }
}

uint32_t 
slist_num_elems(struct slist *l) {
  return l->counter;
}

struct snode *
slist_iter_init(struct slist *l) {
  if ((l != NULL) && (l->front != NULL)) 
    slist_curr = l->front;
  else
    slist_curr = NULL;
  
  return (slist_curr);
}

struct snode *
slist_iter_next(struct slist *l) {
  if (slist_curr != NULL)
    slist_curr = slist_curr->next;
  return(slist_curr);
}




