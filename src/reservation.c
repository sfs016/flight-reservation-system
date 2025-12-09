#include <stdlib.h>
#include <time.h>
#include "reservation.h"
#include <string.h>
#include <stdio.h>

uint32_t reservation_id = 0;
struct slist *reservations = NULL;

void reservation_init() {
  reservations = slist_create();
}

int reservation_add(struct reservation *r, char *p, struct flight *f) {
    if (f == NULL || p == NULL || r == NULL) {
        printf("Error: Invalid reservation parameters\n");
        return 1;
    }
    if (f->available_seats <= 0) {
        return 1;
    }
    strncpy(r->passenger_name, p, sizeof(r->passenger_name) - 1);
    r->passenger_name[sizeof(r->passenger_name) - 1] = '\0';  // Ensure null-termination
    r->flight = f;
    struct snode *current = reservations->front;
    while (current != NULL) {
        struct reservation *existing = (struct reservation *)current->data;
        if (reservation_compare(existing, r) == 1) {
            return 1;
        }
        current = current->next;
    }
    r->id = reservation_id++;
    slist_add_back(reservations, r);
    f->available_seats--;
    return 0;
}

int reservation_compare(struct reservation *r1, struct reservation *r2) {
    if (r1 == NULL || r2 == NULL) {
        fprintf(stderr, "Error: One of the reservations is NULL.\n");
        return 0;
    }
    if (r1->passenger_name == NULL || r2->passenger_name == NULL) {
        fprintf(stderr, "Error: One of the passenger names is NULL.\n");
        return 0;
    }
    if (r1->flight == NULL || r2->flight == NULL) {
        fprintf(stderr, "Error: One of the flights is NULL.\n");
        return 0;
    }
    if (strcmp(r1->passenger_name, r2->passenger_name) != 0) {
        return 0;
    }
    if (flight_compare(r1->flight, r2->flight) != 1) {
        return 0;
    }
    return 1;
}

