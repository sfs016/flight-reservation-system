#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include "flight.h"
#include "reservation.h"

#define VIEW_FLIGHTS 1
#define VIEW_RESERVATIONS 2
#define MAKE_RESERVATION 3

void show_menu();
void list_flights(int sock);
void list_reservations(int sock);
void book_flight(int sock);

void print_flight(struct flight *f, int id) {
    printf("ID: %d - %s %d, origin: %s, destination: %s, available seats: %d,\n",
           id, f->airline_code, f->flight_number, f->origin, f->destination, f->available_seats);
    if (f->departure_time) printf("    Departing at %s", ctime(&f->departure_time));
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s hostname port\n", argv[0]);
        exit(1);
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { perror("socket"); exit(1); }

    struct sockaddr_in srv = {0};
    srv.sin_family = AF_INET;
    srv.sin_port = htons(atoi(argv[2]));

    if (!strcmp(argv[1], "localhost")) {
        srv.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    } else {
        struct hostent *hp = gethostbyname(argv[1]);
        if (!hp) { fprintf(stderr, "Unknown host %s\n", argv[1]); exit(1); }
        memcpy(&srv.sin_addr, hp->h_addr, hp->h_length);
    }

    if (connect(sock, (struct sockaddr *)&srv, sizeof(srv)) < 0) {
        perror("connect"); exit(1);
    }

    char cmd;
    do {
        system("clear");
        show_menu();
        printf("\nCommand: ");
        scanf(" %c", &cmd);
        while (getchar() != '\n');

        switch (cmd) {
            case '1': list_flights(sock); break;
            case '2': list_reservations(sock); break;
            case '3': book_flight(sock); break;
            case '4': printf("Bye!\n"); break;
            default: printf("What?\n"); break;
        }
        if (cmd != '4') { printf("\nHit enter..."); getchar(); }
    } while (cmd != '4');

    close(sock);
    return 0;
}

void show_menu() {
    printf("\n===== Flight Reservation Client ==================\n\n");
    printf("1. View available flights\n");
    printf("2. View existing reservations\n");
    printf("3. Make a new reservation\n");
    printf("4. Exit\n");
    printf("\n===============================================\n");
}

void list_flights(int sock) {
    char cmd = VIEW_FLIGHTS;
    write(sock, &cmd, 1);

    uint32_t count;
    if (read(sock, &count, sizeof(count)) <= 0 || !count) {
        printf("No flights found\n");
        return;
    }

    printf("\nFlights:\n--------\n");
    struct flight f;
    for (int i = 0; i < count; i++) {
        if (read(sock, &f, sizeof(f)) <= 0) break;
        print_flight(&f, i);
    }
}

void list_reservations(int sock) {
    char cmd = VIEW_RESERVATIONS;
    write(sock, &cmd, 1);

    uint32_t count;
    if (read(sock, &count, sizeof(count)) <= 0 || !count) {
        printf("No bookings yet\n");
        return;
    }

    printf("\nYour bookings:\n-------------\n");
    struct { uint32_t id; char name[50]; struct flight f; } res;

    for (int i = 0; i < count; i++) {
        if (read(sock, &res, sizeof(res)) <= 0) break;
        printf("Booking #%u - %s\n", res.id, res.name);
        print_flight(&res.f, -1);
        printf("\n");
    }
}

void book_flight(int sock) {
    char cmd = VIEW_FLIGHTS;
    write(sock, &cmd, 1);

    uint32_t count;
    if (read(sock, &count, sizeof(count)) <= 0 || !count) {
        printf("No flights available\n");
        return;
    }

    struct flight *flights = malloc(count * sizeof(struct flight));
    if (!flights) { printf("Out of memory!\n"); return; }

    printf("\nAvailable flights:\n-----------------\n");
    for (int i = 0; i < count; i++) {
        if (read(sock, &flights[i], sizeof(struct flight)) <= 0) {
            free(flights);
            return;
        }
        print_flight(&flights[i], i);
    }

    int choice;
    printf("\nFlight number: ");
    scanf("%d", &choice);
    while (getchar() != '\n');

    if (choice < 0 || choice >= count || !flights[choice].available_seats) {
        printf("Can't book that flight\n");
        free(flights);
        return;
    }

    char name[50];
    printf("Your name: ");
    if (fgets(name, sizeof(name), stdin) != NULL) {
        size_t len = strlen(name);
        if (len > 0 && name[len-1] == '\n') {
            name[len-1] = 0;
        }
    } else {
        printf("Error reading name\n");
        free(flights);
        return;
    }

    cmd = MAKE_RESERVATION;
    write(sock, &cmd, 1);
    write(sock, &choice, sizeof(choice));
    write(sock, name, sizeof(name));

    char ok;
    if (read(sock, &ok, 1) <= 0) {
        printf("Booking failed\n");
        free(flights);
        return;
    }

    if (ok) {
        struct { uint32_t id; char name[50]; struct flight f; } res;
        if (read(sock, &res, sizeof(res)) > 0) {
            printf("\nBooked!\n");
            printf("Booking #%u - %s\n", res.id, res.name);
            print_flight(&res.f, -1);
        }
    } else printf("Couldn't book the flight\n");

    free(flights);
}
