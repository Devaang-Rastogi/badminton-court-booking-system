#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#include "client.h"

static char *days[] = {"Sunday   ", "Monday   ", "Tuesday  ", "Wednesday", "Thursday ", "Friday   ", "Saturday "};

void bookSlot(int sd, int mode)
{
    int numSlots, timeMapping, numCourts, numDays;
    read(sd, &numDays, sizeof(int));
    read(sd, &numSlots, sizeof(int));
    read(sd, &timeMapping, sizeof(int));
    read(sd, &numCourts, sizeof(int));
    slot **slotList = malloc(numDays * (sizeof(slot *)));
    for (int i = 0; i < numDays; i++)
    {
        slotList[i] = malloc(numSlots * sizeof(slot));
    }
    for (int i = 0; i < numDays; i++)
    {
        for (int j = 0; j < numSlots; j++)
        {
            read(sd, &slotList[i][j], sizeof(slot));
        }
    }
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    printf("Choose day and date; Click to select\n");

    for (int i = 0; i < numDays; i++)
    {
        struct tm temp = *t;
        temp.tm_mday += i;
        mktime(&temp);

        printf("%s %02d-%02d-%04d %d\n",
               days[temp.tm_wday],
               temp.tm_mday,
               temp.tm_mon + 1,
               temp.tm_year + 1900,
               i + 1);
    }

    int day = 0;
    while (1)
    {
        char dayBuffer[100];
        fgets(dayBuffer, sizeof(dayBuffer), stdin);

        char *dayEnd;
        day = strtol(dayBuffer, &dayEnd, 10);

        if (dayEnd == dayBuffer)
        {
            printf("Invalid input\n");
            continue;
        }

        if (day < 1 || day > numDays)
        {
            printf("Invalid day\n");
            continue;
        }
        break;
    }

    printf("Slot number    Slot timings         Courts Left\n");

    for (int i = 1; i <= numSlots; i++)
    {
        struct tm temp = *localtime(&now);
        temp.tm_mday += (day - 1);
        temp.tm_hour = (i + timeMapping) % 24;
        temp.tm_min = 0;
        temp.tm_sec = 0;

        time_t slotEpoch = mktime(&temp);
        if (slotEpoch <= now) continue;

        printf("%02d             %02d:00 - %02d:00        %d\n",
               i,
               (i + timeMapping) % 24,
               (i + timeMapping + 1) % 24,
               slotList[day - 1][i - 1].courtsLeft);
    }

    while (1)
    {
        printf("Enter slot number to book slot. Enter -1 to exit.\n");

        char buffer[100];
        fgets(buffer, sizeof(buffer), stdin);

        char *end;
        int slotNumber = strtol(buffer, &end, 10);

        if (end == buffer)
        {
            printf("Invalid input\n");
            continue;
        }

        if (slotNumber == -1)
        {
            int toBook = 0;
            write(sd, &toBook, sizeof(int));
            printf("Exited successfully\n");
            break;
        }

        if (slotNumber < 1 || slotNumber > numSlots)
        {
            printf("Invalid slot number\n");
            continue;
        }

        struct tm slotTime = *localtime(&now);

        slotTime.tm_mday += (day - 1);
        slotTime.tm_hour = (timeMapping + slotNumber) % 24;
        slotTime.tm_min = 0;
        slotTime.tm_sec = 0;

        time_t slotEpoch = mktime(&slotTime);

        if (slotEpoch <= now)
        {
            printf("Slot has elapsed already\n");
            continue;
        }

        slot slotRead = slotList[day - 1][slotNumber - 1];
        if (!slotRead.courtsLeft)
        {
            printf("Slot not available. Please pick another slot.\n");
            continue;
        }

        booking newBooking;
        int bookingId = -1;
        if (mode == 2)
        {
            printf("Enter your name\n");
            fgets(newBooking.name, sizeof(newBooking.name), stdin);
            newBooking.name[strcspn(newBooking.name, "\n")] = '\0';

            printf("Enter your phone number\n");
            fgets(newBooking.phoneno, sizeof(newBooking.phoneno), stdin);
            newBooking.phoneno[strcspn(newBooking.phoneno, "\n")] = '\0';

            srand(time(NULL));

            printf("Press c to make payment\n");

            char c = '\0';
            while (c != 'c')
            {
                scanf(" %c", &c); // note space before %c to skip whitespace
            }

            int var = rand() % 5;
            sleep(var);

            printf("Payment done\n");

            int x = 100000;
            int id = rand() % x;

            while (id < 10000)
            {
                id = rand() % x;
            }

            newBooking.id = id;
            bookingId = id;
            newBooking.slotno = slotNumber - 1;
            slotRead.courtsLeft--;
        }
        if (mode == 1)
        {
            strcpy(newBooking.name, "ADMIN");
            strcpy(newBooking.phoneno, "0000000000");
            int x = 10000;
            srand(time(NULL));
            int id = rand() % x;

            while (id < 1000)
            {
                id = rand() % x;
            }
            newBooking.id = id;
            bookingId = id;
            newBooking.slotno = slotNumber - 1;
            slotRead.courtsLeft--;
        }

        int toBook = 1;
        write(sd, &toBook, sizeof(int));
        write(sd, &day, sizeof(int));
        write(sd, &slotNumber, sizeof(int));
        write(sd, &newBooking, sizeof(booking));
        int bookingResult = 0;
        if (read(sd, &bookingResult, sizeof(int)) == sizeof(int) && bookingResult == 1)
        {
            if (mode == 2)
            {
                printf("Your id is %d\n", bookingId);
            }
            else
            {
                printf("ID of blocked slot is %d\n", bookingId);
            }
        }
        else
        {
            printf("Slot just got booked. Please try again.\n");
        }
        break;
    }

    for (int i = 0; i < numDays; i++)
    {
        free(slotList[i]);
    }
    free(slotList);
}
