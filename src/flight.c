#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include "flight.h"

time_t flight_time(int minute, int hour, int day, int month, int year) {

  time_t ret_val = 0;    
  struct tm t;

  // zero out the entire data structure
  memset(&t, 0, sizeof(struct tm));

  t.tm_sec = 0;
  t.tm_min = minute;
  t.tm_hour = hour;
  t.tm_mday = day;
  t.tm_mon = month - 1;
  t.tm_year = year - 1900;

  ret_val = mktime(&t); 
  return(ret_val);
}

int flight_compare(struct flight* f1, struct flight* f2) {
     if (memcmp(f1->airline_code, f2->airline_code, sizeof(f1->airline_code)) != 0)
         return 0;
     if (f1->flight_number != f2->flight_number)
         return 0;
     if (memcmp(f1->origin, f2->origin, sizeof(f1->origin)) != 0)
         return 0;
     if (memcmp(f1->destination, f2->destination, sizeof(f1->destination)) != 0)
         return 0;
     if (f1->departure_time != f2->departure_time)
         return 0;
     if (f1->available_seats != f2->available_seats)
         return 0;

     return 1;
 }

void flight_print(int fd, const struct flight *f, int id) {

  dprintf(fd, "ID: %d - %s %d, origin: %s, destination: %s, available seats: %d,\n    Departing at %s\n",
	  id, f->airline_code, f->flight_number, f->origin, f->destination, f->available_seats,
         ctime(&f->departure_time));

}

void flight_traverse_print(int fd, struct slist *l) {
  int id = 0;
  struct snode *n = slist_iter_init(l);
  if (n != NULL) {
    while (n != NULL) {
      flight_print(fd, (struct flight *) n->data, id);
      n = slist_iter_next(l);
      id++;
    }
  } else {
    dprintf(fd, "No flights to display.\n");
  }
}

void flight_traverse_save(int fd, struct slist *l) {

  // YOUR CODE HERE
    struct snode *n = slist_iter_init(l);

    if (n != NULL) {
        while (n != NULL) {
            struct flight *f = (struct flight *) n->data;
            ssize_t bytes_written = write(fd, f, sizeof(struct flight));
            if (bytes_written != sizeof(struct flight)) {
            perror("write error in f_save");
            exit(-1);
            }   
            n = slist_iter_next(l);
        }
    }
}
