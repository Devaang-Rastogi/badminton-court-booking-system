#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#include "server.h"

void sendMacros(int ns)
{
    int numDays = NUMDAYS, numSlots = NUMSLOTS, timeMapping = TIMEMAPPING, numCourts = NUMCOURTS;
    write(ns, &numDays, sizeof(int));
    write(ns, &numSlots, sizeof(int));
    write(ns, &timeMapping, sizeof(int));
    write(ns, &numCourts, sizeof(int));
}

void slotBookResponse(int ns)
{
    sendMacros(ns);
    for (int i = 0; i < NUMDAYS; i++)
    {
        for (int j = 0; j < NUMSLOTS; j++)
        {
            write(ns, &slotList[i][j], sizeof(slot));
        }
    }
    int toBook;
    read(ns, &toBook, sizeof(int));
    if (!toBook) return;
    int day, slotNumber;
    read(ns, &day, sizeof(int));
    read(ns, &slotNumber, sizeof(int));
    day--, slotNumber--;
    booking temp;
    read(ns, &temp, sizeof(booking));
    pthread_mutex_lock(&globalMutex);
    if (slotList[day][slotNumber].courtsLeft <= 0)
    {
        pthread_mutex_unlock(&globalMutex);
        int result = 0;
        write(ns, &result, sizeof(int));
        return;
    }
    slotList[day][slotNumber].courtsLeft--;
    int numPeople = NUMCOURTS - slotList[day][slotNumber].courtsLeft;
    time_t now = time(NULL);
    struct tm t = *localtime(&now);
    normalize(&t);
    t.tm_mday += day;
    mktime(&t);
    temp.date = t;
    bookingList[BOOKING_IDX(day, slotNumber, numPeople - 1)] = temp;
    pthread_mutex_unlock(&globalMutex);
    int result = 1;
    write(ns, &result, sizeof(int));
}

void *process_client(void *arg)
{
    struct args *a = (struct args *)arg;
    int ns = a->ns;
    free(a);
    int role;
    read(ns, &role, sizeof(int));
    if (role == 1)
    {
        char password[20];
        read(ns, password, sizeof(password));
        if (strcmp(password, PASSWORD) == 0)
        {
            int result = 1;
            write(ns, &result, sizeof(int));
        }
        else
        {
            int result = 0;
            write(ns, &result, sizeof(int));
        }
    }
    int command;
    read(ns, &command, sizeof(int));
    if (role == 1)
    {
        if (command == 1)
        {
            sendMacros(ns);
            for (int i = 0; i < NUMDAYS; i++)
            {
                for (int j = 0; j < NUMSLOTS; j++)
                {
                    for (int k = 0; k < NUMCOURTS; k++)
                    {
                        if (bookingList[BOOKING_IDX(i, j, k)].id != 0)
                        {
                            int signal = 1;
                            write(ns, &signal, sizeof(int));
                            write(ns, &bookingList[BOOKING_IDX(i, j, k)], sizeof(booking));
                        }
                        else
                        {
                            int signal = 0;
                            write(ns, &signal, sizeof(int));
                        }
                    }
                }
            }
        }
        if (command == 2)
        {
            slotBookResponse(ns);
        }
    }
    if (role == 2)
    {
        if (command == 4)
        {
            close(ns);
            return NULL;
        }
        if (command == 1)
        {
            slotBookResponse(ns);
        }
        if (command == 2)
        {
            sendMacros(ns);
            write(ns, bookingList, NUMDAYS * NUMSLOTS * NUMCOURTS * sizeof(booking));
        }
        if (command == 3)
        {
            sendMacros(ns);
            write(ns, bookingList, NUMDAYS * NUMSLOTS * NUMCOURTS * sizeof(booking));
            int bookingIndex;
            read(ns, &bookingIndex, sizeof(int));
            int day = bookingIndex / (NUMSLOTS * NUMCOURTS);
            int slotNumber = (bookingIndex % (NUMSLOTS * NUMCOURTS)) / NUMCOURTS;
            pthread_mutex_lock(&globalMutex);
            slotList[day][slotNumber].courtsLeft++;
            bookingList[bookingIndex].id = 0;
            bookingList[bookingIndex].name[0] = '\0';
            bookingList[bookingIndex].phoneno[0] = '\0';
            pthread_mutex_unlock(&globalMutex);
        }
    }
    return NULL;
}
