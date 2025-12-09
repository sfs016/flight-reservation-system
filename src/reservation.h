#ifndef _RESERVATION_H_
#define _RESERVATION_H_

#include <stdint.h>
#include "slist.h"
#include "flight.h"

struct flight;

// Reservation structure
struct reservation {
  uint32_t id; // unique id number for the reservation
  char passenger_name[50]; // fixed buffer for passenger name
  struct flight *flight; // pointer to the associated flight
};

// Variables

extern uint32_t reservation_id; // next unique number for reservation id

// Lists
extern struct slist *reservations;

// Function prototypes

/**
 * initialize reservation list
 */

void reservation_init();

/**
 * make new reservation
 *
 * @param f is a pointer to a flight structure
 * @param p is a pointer to a string with passenger name
 */

int reservation_add(struct reservation *r, char *p, struct flight *f);

int reservation_compare(struct reservation *r1, struct reservation *r2);



#endif /* _RESERVATION_H_ */
