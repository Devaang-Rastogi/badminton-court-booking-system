# Badminton Court Booking System

A client-server based Badminton Court Booking System developed in C that demonstrates core Operating Systems concepts including multithreading, synchronization, file handling, file locking, socket programming, and inter-process communication.

## Overview

This project was developed as an Operating Systems laboratory project to simulate a real-world badminton court reservation system. The application allows multiple users to simultaneously book, view, and cancel court reservations while ensuring data consistency and concurrency safety.

The system follows a client-server architecture where multiple clients connect to a central server using TCP sockets. The server manages bookings, synchronization, persistence, and administrative operations.

---

## Features

### Guest Features

* Book badminton courts
* View booking details using Booking ID
* Cancel existing bookings
* View available slots

### Admin Features

* Secure admin authentication
* View all bookings
* Block courts for maintenance
* Monitor court availability

### System Features

* Multi-user concurrent booking support
* Persistent storage of bookings
* Automatic periodic saving
* Rolling booking window for future reservations
* Graceful server shutdown with data preservation
* Prevention of double booking through synchronization

---

## Operating System Concepts Demonstrated

### Multithreading

Each connected client is handled by a separate server thread, allowing multiple users to interact with the system simultaneously.

### Synchronization

Mutex locks are used to protect shared resources such as:

* Booking lists
* Slot availability data
* Court status information

This prevents race conditions during concurrent booking requests.

### Socket Programming

TCP sockets provide communication between clients and the server.

### File Handling & Persistence

Booking and slot data are stored persistently in files, ensuring reservations survive server restarts.

### File Locking

File locking mechanisms are used to prevent data corruption during concurrent write operations.

### Inter-Process Communication (IPC)

Signal handling is implemented to safely terminate the server and save all data before shutdown.

---

## System Architecture

```text
+------------+        TCP Socket        +------------+
|  Client 1  | -----------------------> |            |
+------------+                          |            |
                                        |            |
+------------+        TCP Socket        |   Server   |
|  Client 2  | -----------------------> |            |
+------------+                          |            |
                                        |            |
+------------+        TCP Socket        |            |
|  Client N  | -----------------------> |            |
+------------+                          +------------+
                                               |
                                               |
                                               v
                                     +------------------+
                                     | Persistent Files |
                                     +------------------+
```

---

## Project Structure

```text
BadmintonCourtBookingSystem/
│
├── header.h
│
├── Client/
│   ├── client.c
│   └── client_booking.c
│
├── Server/
│   ├── server.c
│   ├── server_handlers.c
│   └── server_storage.c
│
├── Makefile
│
└── README.md
```

### File Description

| File              | Purpose                                            |
| ----------------- | -------------------------------------------------- |
| header.h          | Shared data structures and constants               |
| client.c          | Client UI and menu handling                        |
| client_booking.c  | Booking workflow implementation                    |
| server.c          | Main server initialization and connection handling |
| server_handlers.c | Client request processing                          |
| server_storage.c  | Persistent storage and booking management          |

---

## Building the Project

### Prerequisites

* GCC Compiler
* POSIX Threads (pthread)
* Linux/Unix Environment

### Compile

```bash
make all
```

Or build individually:

```bash
make server
make client
```

### Clean Build Files

```bash
make clean
```

---

## Running the Application

### Start Server

```bash
./server
```

### Start Client

Open a separate terminal:

```bash
./client
```

---

## Booking Workflow

1. Connect to the server.
2. Select Guest mode.
3. Choose a day and time slot.
4. Enter customer details.
5. Confirm booking.
6. Receive a unique Booking ID.

The Booking ID can later be used to:

* View booking details
* Cancel reservations

---

## Concurrency Handling

The system correctly handles scenarios where multiple users attempt to reserve the same slot simultaneously.

Synchronization through mutex locks ensures:

* No duplicate bookings
* Accurate court availability
* Consistent shared state

---

## Error Handling

The system includes protection against:

* Invalid user input
* Invalid booking IDs
* Booking unavailable slots
* Past-date reservations
* Memory allocation failures
* Unauthorized admin access
* Empty storage files
* Concurrent file write conflicts

Input validation is implemented using safe parsing techniques such as `fgets()` and `strtol()`.

---

## Future Improvements

* Graphical User Interface (GUI)
* Online payment integration
* Database backend (MySQL/PostgreSQL)
* Email/SMS booking notifications
* User account management
* Web-based client interface
* Customizable number of slots/days

---

## Learning Outcomes

This project demonstrates practical implementation of:

* Process Communication
* Thread Management
* Synchronization Mechanisms
* Mutual Exclusion
* File Systems
* Socket Programming
* Signal Handling
* Concurrent Server Design

---
