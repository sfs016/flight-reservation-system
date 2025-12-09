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

#ifndef _SLIST_H_
#define _SLIST_H_

#include <stdint.h>
#include <stdbool.h>
#include "snode.h"

/**
 * Singly-linked list.
 */
struct slist {
  struct snode *front;
  struct snode *back;
  uint32_t counter;
};

/**
 * Allocates new dlist dynamically.
 * 
 * @return pointer to the list.
 */
struct slist *
slist_create();

/** 
 * Getter for the node at the front of a list.
 * 
 * @param l
 * @return pointer to the node at the front of l
 */
struct snode *
slist_front(struct slist *l);

/** 
 * Getter for the node at the back of a list.
 * 
 * @param l
 * @return pointer to the node at the back of l
 */
struct snode *
slist_back(struct slist *l);

/** 
 * Inserts new node in slist after the last node.
 *
 * @param l pointer to the list (non-NULL)
 * @param ptr pointer to generic data to store in new list node
 *
 */
void
slist_add_back(struct slist *l, void *ptr);

/** 
 * Inserts new node in slist before the first node.
 *
 * @param l pointer to the list (non-NULL)
 * @param ptr pointer to generic data to store in new list node
 *
 */
void
slist_add_front(struct slist *l, void *ptr);

/** 
 * Returns the number of elements in the list (nodes).
 *
 * @param l pointer to the list (non-NULL)
 */
uint32_t
slist_num_elems(struct slist *l);

/**
 * Returns pointer to front of the list
 * and initializes internal pointer used in traversal
 *
 * @return pointer to first item in the list
 */
struct snode *
slist_iter_init(struct slist *l);

/**
 * Returns pointer to next node in the list
 * and moves internal pointer used in traversal
 *
 * @return pointer to next item in the list
 */
struct snode *
slist_iter_next(struct slist *l);


#endif /* _SLIST_H_ */
