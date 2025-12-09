#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <limits.h>
#include "flight.h"
#include "slist.h"
#include "reservation.h"

#define QLEN 6
#define VIEW_FLIGHTS 1
#define VIEW_RESERVATIONS 2
#define MAKE_RESERVATION 3
#define WRITE_ERROR -1

struct slist *flights;
struct slist *bookings;

void handle_client(int sock);
void run_server(int port);
int load_data(const char *file);
int save_data(const char *file);
int add_new_flight();
void cleanup_reservations();

// Helper function to safely write to socket
int safe_write(int sock, const void *buf, size_t len) {
    ssize_t written = write(sock, buf, len);
    if (written != len) {
        perror("write error");
        return WRITE_ERROR;
    }
    return 0;
}

// Cleanup function for reservations
void cleanup_reservations() {
    struct snode *node = slist_iter_init(bookings);
    while (node) {
        free(node->data);
        node = slist_iter_next(bookings);
    }
    // Note: This assumes slist_create allocated the list
    free(bookings);
}

struct res_data {
    uint32_t id;
    char name[50];
    struct flight f;
};

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s port\n", argv[0]);
        exit(1);
    }

    int port = atoi(argv[1]);
    if (port <= 0) {
        printf("Bad port number\n");
        exit(1);
    }

    flights = slist_create();
    bookings = slist_create();

    char cmd;
    do {
        system("clear");
        printf("\n===== Flight Reservation Server ==================\n\n");
        printf("1. View available flights\n");
        printf("2. Add a new flight\n");
        printf("3. Save flights to file\n");
        printf("4. Load flights from file\n");
        printf("5. Start network service\n");
        printf("\n===============================================\n");

        cmd = getchar();
        while (getchar() != '\n');

        switch (cmd) {
            case '1':
                printf("\nCurrent flights:\n");
                printf("--------------\n");
                flight_traverse_print(1, flights);
                printf("\nHit enter...");
                getchar();
                break;
            case '2':
                add_new_flight();
                printf("\nHit enter...");
                getchar();
                break;
            case '3': {
                char fname[100];
                printf("\nSave to: ");
                scanf("%s", fname);
                while (getchar() != '\n');
                save_data(fname);
                printf("\nHit enter...");
                getchar();
                break;
            }
            case '4': {
                char fname[100];
                printf("\nLoad from: ");
                scanf("%s", fname);
                while (getchar() != '\n');
                load_data(fname);
                printf("\nHit enter...");
                getchar();
                break;
            }
            case '5':
                printf("\nStarting server...\n");
                run_server(port);
                break;
            default:
                printf("\nHuh?\n");
                printf("\nHit enter...");
                getchar();
                break;
        }
    } while (cmd != '5');

    // Add cleanup at exit
    atexit(cleanup_reservations);

    return 0;
}

void handle_client(int sock) {
    char cmd;
    while (read(sock, &cmd, 1) > 0) {
        switch (cmd) {
            case VIEW_FLIGHTS: {
                uint32_t count = slist_num_elems(flights);
                if (safe_write(sock, &count, sizeof(count)) == WRITE_ERROR) {
                    return;
                }

                struct snode *node = slist_iter_init(flights);
                while (node) {
                    if (safe_write(sock, node->data, sizeof(struct flight)) == WRITE_ERROR) {
                        return;
                    }
                    node = slist_iter_next(flights);
                }
                break;
            }

            case VIEW_RESERVATIONS: {
                uint32_t count = slist_num_elems(bookings);
                if (safe_write(sock, &count, sizeof(count)) == WRITE_ERROR) {
                    return;
                }

                struct snode *node = slist_iter_init(bookings);
                while (node) {
                    struct reservation *r = node->data;
                    struct res_data res = {0};
                    res.id = r->id;
                    strncpy(res.name, r->passenger_name, 49);
                    if (r->flight) memcpy(&res.f, r->flight, sizeof(struct flight));
                    else {
                        strcpy(res.f.airline_code, "??");
                        strcpy(res.f.origin, "???");
                        strcpy(res.f.destination, "???");
                    }
                    if (safe_write(sock, &res, sizeof(res)) == WRITE_ERROR) {
                        return;
                    }
                    node = slist_iter_next(bookings);
                }
                break;
            }

            case MAKE_RESERVATION: {
                int idx;
                char name[50], ok = 0;
                if (read(sock, &idx, sizeof(idx)) <= 0 ||
                    read(sock, name, sizeof(name)) <= 0) {
                    safe_write(sock, &ok, 1);
                    break;
                }

                // Validate index
                if (idx < 0 || idx >= slist_num_elems(flights)) {
                    safe_write(sock, &ok, 1);
                    break;
                }

                struct flight *f = NULL;
                struct snode *node = slist_iter_init(flights);
                for (int i = 0; i < idx && node; i++) {
                    node = slist_iter_next(flights);
                }

                if (node && (f = node->data) && f->available_seats > 0) {
                    // Check for reservation_id overflow
                    if (reservation_id == UINT32_MAX) {
                        printf("Error: Maximum reservation ID reached\n");
                        safe_write(sock, &ok, 1);
                        break;
                    }

                    struct reservation *r = malloc(sizeof(struct reservation));
                    if (r) {
                        r->id = reservation_id++;
                        strncpy(r->passenger_name, name, 49);
                        r->passenger_name[49] = 0;
                        r->flight = f;
                        f->available_seats--;
                        slist_add_back(bookings, r);
                        ok = 1;
                    }
                }

                if (safe_write(sock, &ok, 1) == WRITE_ERROR) {
                    return;
                }

                if (ok) {
                    struct res_data res = {0};
                    res.id = reservation_id - 1;
                    strncpy(res.name, name, 49);
                    memcpy(&res.f, f, sizeof(struct flight));
                    if (safe_write(sock, &res, sizeof(res)) == WRITE_ERROR) {
                        return;
                    }
                }
                break;
            }
        }
    }
}

void run_server(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    int yes = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    struct sockaddr_in srv = {0};
    srv.sin_family = AF_INET;
    srv.sin_addr.s_addr = htonl(INADDR_ANY);
    srv.sin_port = htons(port);

    if (bind(sock, (struct sockaddr *)&srv, sizeof(srv)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sock, QLEN) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server running on port %d\n", port);

    while (1) {
        struct sockaddr_in client;
        socklen_t client_len = sizeof(client);
        int client_sock = accept(sock, (struct sockaddr *)&client, &client_len);

        if (client_sock < 0) {
            perror("accept");
            continue;
        }

        printf("Got connection\n");
        handle_client(client_sock);
        close(client_sock);
        printf("Client gone\n");
    }
}

int load_data(const char *file) {
    int fd = open(file, O_RDONLY);
    if (fd < 0) {
        perror(file);
        return -1;
    }

    struct flight f;
    while (read(fd, &f, sizeof(f)) == sizeof(f)) {
        struct flight *new = malloc(sizeof(struct flight));
        if (new) {
            *new = f;
            slist_add_back(flights, new);
        }
    }

    close(fd);
    printf("Loaded flights from %s\n", file);
    return 0;
}

int save_data(const char *file) {
    int fd = open(file, O_WRONLY|O_CREAT|O_TRUNC, 0644);
    if (fd < 0) {
        perror(file);
        return -1;
    }

    flight_traverse_save(fd, flights);
    close(fd);
    printf("Saved flights to %s\n", file);
    return 0;
}

int add_new_flight() {
    struct flight *f = malloc(sizeof(struct flight));
    if (!f) return -1;

    printf("Airline (2 chars): ");
    scanf("%2s", f->airline_code);
    while (getchar() != '\n');

    printf("Flight number: ");
    scanf("%d", &f->flight_number);
    while (getchar() != '\n');

    printf("From (3 chars): ");
    scanf("%3s", f->origin);
    while (getchar() != '\n');

    printf("To (3 chars): ");
    scanf("%3s", f->destination);
    while (getchar() != '\n');

    int d, m, y, h, min;
    printf("Day: "); scanf("%d", &d);
    printf("Month: "); scanf("%d", &m);
    printf("Year: "); scanf("%d", &y);
    printf("Hour (24h): "); scanf("%d", &h);
    printf("Min: "); scanf("%d", &min);
    while (getchar() != '\n');

    printf("Seats: ");
    scanf("%d", &f->available_seats);
    while (getchar() != '\n');

    f->departure_time = flight_time(min, h, d, m, y);
    slist_add_back(flights, f);

    printf("\nAdded flight:\n");
    flight_print(1, f, 0);
    return 0;
}
