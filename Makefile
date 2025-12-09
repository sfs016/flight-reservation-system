CC = gcc
CFLAGS = -std=gnu99 -Wall -g #-DDEBUG
SRC_DIR = src

EXECS = $(SRC_DIR)/flightClient $(SRC_DIR)/flightServer
OBJS = $(SRC_DIR)/slist.o $(SRC_DIR)/snode.o $(SRC_DIR)/flight.o $(SRC_DIR)/reservation.o

all: $(EXECS)

$(SRC_DIR)/snode.o: $(SRC_DIR)/snode.h $(SRC_DIR)/snode.c
	$(CC) $(CFLAGS) -c $(SRC_DIR)/snode.c -o $(SRC_DIR)/snode.o

$(SRC_DIR)/slist.o: $(SRC_DIR)/slist.h $(SRC_DIR)/slist.c $(SRC_DIR)/snode.o
	$(CC) $(CFLAGS) -c $(SRC_DIR)/slist.c -o $(SRC_DIR)/slist.o

$(SRC_DIR)/flight.o: $(SRC_DIR)/slist.o $(SRC_DIR)/flight.h $(SRC_DIR)/flight.c
	$(CC) $(CFLAGS) -c $(SRC_DIR)/flight.c -o $(SRC_DIR)/flight.o

$(SRC_DIR)/reservation.o: $(SRC_DIR)/reservation.h $(SRC_DIR)/reservation.c $(SRC_DIR)/flight.o $(SRC_DIR)/slist.o
	$(CC) $(CFLAGS) -c $(SRC_DIR)/reservation.c -o $(SRC_DIR)/reservation.o

$(SRC_DIR)/flightClient: $(SRC_DIR)/flightClient.c $(OBJS)
	$(CC) $(CFLAGS) -o $(SRC_DIR)/flightClient $(SRC_DIR)/flightClient.c $(OBJS)

$(SRC_DIR)/flightServer: $(SRC_DIR)/flightServer.c $(OBJS)
	$(CC) $(CFLAGS) -o $(SRC_DIR)/flightServer $(SRC_DIR)/flightServer.c $(OBJS)

.PHONY: clean
clean:
	/bin/rm -rf $(EXECS) $(OBJS) $(SRC_DIR)/*~ $(SRC_DIR)/*.o
