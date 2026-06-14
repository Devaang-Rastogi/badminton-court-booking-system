#ifndef SERVER_H
#define SERVER_H

#include <pthread.h>
#include <signal.h>

#include "header.h"

#define NUMCOURTS 3
#define NUMDAYS 4
#define NUMSLOTS 18
#define TIMEMAPPING 7
#define BOOKING_IDX(d, s, c) ((d) * NUMSLOTS * NUMCOURTS + (s) * NUMCOURTS + (c))
#define PASSWORD "B@dminAdmin123"

struct args {
    int sd;
    int ns;
};

extern pthread_mutex_t globalMutex;
extern volatile sig_atomic_t stop;
extern int sd;

extern booking bookingList[NUMDAYS * NUMSLOTS * NUMCOURTS];
extern slot slotList[NUMDAYS][NUMSLOTS];

void sendMacros(int ns);
void normalize(struct tm *t);
void slotBookResponse(int ns);
void *process_client(void *arg);

void initializeAllBookings(void);
void initializeAllSlots(void);
void loadSlots(void);
void loadBookings(void);
void syncSlotsFromBookings(void);
void saveSlots(void);
void saveBookings(void);
void saverFunction(void);

#endif
