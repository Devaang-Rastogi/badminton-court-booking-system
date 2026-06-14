# Badminton Court Booking System

This is a simple client-server program for booking badminton courts. It's built in C with multi-threading so the server can handle multiple bookings at the same time.

## What does it do?

Basically, you have 3 courts and 4 days to book. Each day has 18 time slots. The server keeps track of which courts are available, and clients can connect and make reservations. Your bookings get saved so even if the server shuts down, they're not lost.

## How to build it

Just run make:

    make all

Or if you only want the server or client:

    make server
    make client

To clean up:

    make clean

## Running it

Start the server first:

    ./server

It runs on port 8080. Then in another terminal, start the client:

    ./client

Follow the prompts to book a slot. You'll need to enter your name, phone number, and pick a date and time.

## How it works

There are 3 courts available. Each day is split into 18 time slots. When you make a booking, the server checks if a court is free at that time and then reserves it for you. The server uses locks to make sure two people don't book the same court at the same time. All the booking info gets saved to files so it's still there when the server restarts.

## Files

header.h - has the data structures and constants used everywhere

Server/
  server.c - the main server code
  server_handlers.c - handles the client requests
  server_storage.c - reads and writes the booking data

Client/
  client.c - the main client program
  client_booking.c - the booking logic

## Admin stuff

There's an admin password for admin access: B@dminAdmin123

## Requirements

You need GCC, pthread, and Linux/Unix. Pretty standard stuff.

This was made for OS LAB as a mini project.
