/*                                                                                                         
 * Copyright (c) 2025 Bucknell University                                                                  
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

#ifndef _FLIGHT_H_
#define _FLIGHT_H_

#include <time.h>
#include "slist.h"

/**
 * Flight structure
 */
struct flight {
  char airline_code[3];
  int flight_number;
  char origin[4];
  char destination[4];
  time_t departure_time;
  int available_seats;
};

/**
 * Set flight time.
 *
 * @param struct flight* pointer to flight structure
 * @param minute of the flight departure
 * @param hour of the flight departure
 * @param day of the flight departure
 * @param month of the flight departure
 * @param year of the flight departure
 *
 * calls mktime(3) and sets the departure_time field of f according to parameters
 */
time_t flight_time(int minute, int hour, int day, int month, int year); 

/**
 * Compare the deep contents of two flight structures.
 * 
 * @param struct flight* f1 pointer to first flight structure
 * @param struct flight* f2 pointer to second flight structure
 * 
 * @return 0 if the contents are equal and non-zero otherwise
 */
int flight_compare(struct flight* f1, struct flight* f2);

/**
 * Print the data in a flight structure. 
 * 
 * @param fd file descriptor for output
 * @param f flight structure to print
 * @param id unique identifier for the flight
 */
void flight_print(int fd, const struct flight *f, int id);

/** 
 * Traverse a list of flights and dump the data on each one to a file descriptor.
 *
 * @param fd file descriptor for output
 * @param l singly-linked list with a flight on each node 
 */
void flight_traverse_print(int fd, struct slist *l);

/** 
 * Traverse a list of flights and dump the data on each one to a file descriptor.
 *
 * @param fd file descriptor for output
 * @param l singly-linked list with a flight on each node 
 */
void flight_traverse_save(int fd, struct slist *l);

#endif
