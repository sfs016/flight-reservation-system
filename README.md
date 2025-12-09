# Flight Reservation System

A complete TCP-based flight reservation system implemented in C, featuring a server-client architecture with interactive menus, file persistence, and robust error handling.

## Overview

This project implements a networked flight reservation system where clients can connect to a server to view available flights, check existing reservations, and make new bookings. The system includes:

- **Server**: Manages flight data, handles client connections, and processes reservation requests
- **Client**: Interactive command-line interface for users to interact with the reservation system
- **Persistence**: Save and load flight data from files
- **Error Handling**: Comprehensive input validation and error recovery

## Features

- View available flights
- View existing reservations
- Make new flight reservations
- Add flights through server menu
- Save/load flight data to/from files
- TCP-based client-server communication
- Input validation and error handling
- Safe socket write operations

## Requirements

- GCC compiler
- Linux/Unix system with POSIX sockets support
- Make build system

## Building

Compile the project using the provided Makefile:

```bash
make
```

This will create two executables:
- `src/flightServer` - The server application
- `src/flightClient` - The client application

To clean build artifacts:

```bash
make clean
```

## Usage

### Starting the Server

1. Start the server on a specific port:

```bash
./src/flightServer <port>
```

Example:
```bash
./src/flightServer 5000
```

2. The server will display an interactive menu:
   - **Option 1**: View available flights
   - **Option 2**: Add a new flight
   - **Option 3**: Save flights to file
   - **Option 4**: Load flights from file
   - **Option 5**: Start network service (begins accepting client connections)

3. Select option 5 to start accepting client connections. The server will then listen for incoming connections on the specified port.

### Running the Client

In a separate terminal, connect to the server:

```bash
./src/flightClient <hostname> <port>
```

Example:
```bash
./src/flightClient localhost 5000
```

The client provides an interactive menu:
- **Option 1**: View available flights
- **Option 2**: View existing reservations
- **Option 3**: Make a new reservation
- **Option 4**: Exit

### Example Session

**Server Side:**
```bash
$ ./src/flightServer 5000

===== Flight Reservation Server ==================

1. View available flights
2. Add a new flight
3. Save flights to file
4. Load flights from file
5. Start network service

===============================================
5

Starting server...
Server running on port 5000
Got connection
Client gone
```

**Client Side:**
```bash
$ ./src/flightClient localhost 5000

===== Flight Reservation Client ==================

1. View available flights
2. View existing reservations
3. Make a new reservation
4. Exit

===============================================

Command: 1

Flights:
--------
ID: 0 - AA 100, origin: JFK, destination: LAX, available seats: 150,
    Departing at Mon Apr 25 12:10:00 2024
```

## Project Structure

```
flight-reservation-system/
├── README.md
├── Makefile
├── src/
│   ├── flightServer.c      # Server implementation
│   ├── flightClient.c      # Client implementation
│   ├── flight.h            # Flight data structures
│   ├── flight.c            # Flight operations
│   ├── reservation.h       # Reservation structures
│   ├── reservation.c       # Reservation management
│   ├── slist.h             # Singly-linked list header
│   ├── slist.c             # List implementation
│   ├── snode.h             # List node header
│   └── snode.c             # Node implementation
└── data/                   # Optional: flight data files
```

## Protocol

The client-server protocol uses simple command bytes:

- `1` (VIEW_FLIGHTS): Client requests flight list, server responds with count followed by flight structs
- `2` (VIEW_RESERVATIONS): Client requests reservations, server responds with count followed by reservation data
- `3` (MAKE_RESERVATION): Client sends flight index and passenger name, server responds with success status and reservation details

## File Format

Flight data files store binary flight structures. Use the server menu options 3 and 4 to save/load flights.

## Error Handling

The server includes:
- Input validation for flight indices
- Reservation ID overflow protection
- Safe socket write operations
- Proper resource cleanup

## License

This project is part of CSCI 307 Networks and Security coursework at Bucknell University.

## Author

Developed as part of CSCI 307 coursework.

---

*README generated with AI assistance*

