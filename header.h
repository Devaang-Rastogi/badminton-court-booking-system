#ifndef HEADER_H
#define HEADER_H

#include <time.h>

#define PORT 8080

typedef struct slot {
    int slotno;
    int courtsLeft;
} slot;

typedef struct booking {
    struct tm date;
    int slotno;
    int id;
    char name[30];
    char phoneno[11];
} booking;

#endif