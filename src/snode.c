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
#include "snode.h"

struct snode *snode_create() {
  return calloc(1, sizeof(struct snode));
}

void snode_setdata(struct snode *n, void *ptr) {
  n->data = ptr;
}

void *snode_destroy(struct snode *n) {
	void *ptr = n->data;
	free(n);
	return ptr;
}

void snode_obliterate(struct snode *n) {
	free(n->data);
	free(n);
} 
