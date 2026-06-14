#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>

#include "server.h"

void normalize(struct tm *t)
{
    t->tm_hour = 0;
    t->tm_min = 0;
    t->tm_sec = 0;
    mktime(t);
}

void initializeAllBookings()
{
    int fd = open("BookingFile", O_CREAT | O_RDWR | O_TRUNC, 0644);
    booking myBooking;
    myBooking.id = 0;
    myBooking.name[0] = '\0';
    myBooking.phoneno[0] = '\0';
    for (int i = 0; i < NUMDAYS; i++)
    {
        time_t now = time(NULL);
        struct tm t = *localtime(&now);
        normalize(&t);
        t.tm_mday += i;
        time_t bookingEpoch = mktime(&t);
        t = *localtime(&bookingEpoch);
        for (int j = 0; j < NUMSLOTS; j++)
        {
            myBooking.slotno = j;
            myBooking.date = t;
            for (int k = 0; k < NUMCOURTS; k++)
            {
                write(fd, &myBooking, sizeof(booking));
            }
        }
    }
    close(fd);
}

void initializeAllSlots() 
{
    int fd = open("SlotFile", O_CREAT | O_RDWR | O_TRUNC, 0644);
    slot mySlot;
    mySlot.courtsLeft = NUMCOURTS;
    for (int i = 0; i < NUMDAYS; i++)
    {
        for (int j = 0; j < NUMSLOTS; j++)
        {
            mySlot.slotno = j;
            write(fd, &mySlot, sizeof(slot));
        }
    }
    close(fd);
}

void loadSlots()
{
    slot mySlot;
    int fd = open("SlotFile", O_CREAT | O_RDONLY, 0644);
    if (!read(fd, &mySlot, sizeof(slot)))
    {
        close(fd);
        initializeAllSlots();
        fd = open("SlotFile", O_CREAT | O_RDONLY, 0644);
    }
    for (int i = 0; i < NUMDAYS; i++)
    {
        for (int j = 0; j < NUMSLOTS; j++)
        {
            read(fd, &mySlot, sizeof(slot));
            slotList[i][j] = mySlot;
        }
    }
    close(fd);
}

void loadBookings()
{
    int fd = open("BookingFile", O_CREAT | O_RDONLY, 0644);
    if (fd < 0)
    {
        perror("open");
        return;
    }
    booking myBooking;
    if (!read(fd, &myBooking, sizeof(booking)))
    {
        close(fd);
        initializeAllBookings();
        fd = open("BookingFile", O_CREAT | O_RDONLY, 0644);
        lseek(fd, 0, SEEK_SET);
        read(fd, &myBooking, sizeof(booking));
    }
    struct tm lastSync = myBooking.date;
    time_t now = time(NULL);
    struct tm today = *localtime(&now);
    normalize(&lastSync);
    normalize(&today);
    time_t lastSyncT = mktime(&lastSync);
    time_t todayT = mktime(&today);
    int diff = (todayT - lastSyncT) / 86400;
    if (diff == 0)
    {
        int total = NUMDAYS * NUMSLOTS * NUMCOURTS;
        lseek(fd, 0, SEEK_SET);
        int i = 0;
        while (i < total && read(fd, &bookingList[i], sizeof(booking)) == sizeof(booking))
        {
            i++;
        }
    }
    else if (diff < NUMDAYS)
    {
        int i = 0;
        int total = NUMDAYS * NUMSLOTS * NUMCOURTS;
        lseek(fd, 0, SEEK_SET);
        while (i < total && read(fd, &bookingList[i], sizeof(booking)) == sizeof(booking))
        {
            i++;
        }
        int temp;
        for (int i = 0; i / (NUMCOURTS * NUMSLOTS) + diff < NUMDAYS; i++)
        {
            bookingList[i] = bookingList[i + diff * NUMSLOTS * NUMCOURTS];
            temp = i;
        }
        temp++;
        time_t newT = time(NULL);
        struct tm t = *localtime(&newT);
        t.tm_hour = 0;
        t.tm_min = 0;
        t.tm_sec = 0;
        newT = mktime(&t);
        newT += ((time_t)diff + (time_t)NUMDAYS) * ((time_t)86400);
        t = *localtime(&newT);
        booking myBooking;
        myBooking.id = 0;
        myBooking.name[0] = '\0';
        myBooking.phoneno[0] = '\0';
        int counter = 0;
        for (int i = temp; i < total; i++)
        {
            if (counter == NUMSLOTS * NUMCOURTS)
            {
                time_t tEpoch = mktime(&t);
                tEpoch += 86400;
                t = *localtime(&tEpoch);
                counter = 0;
            }
            myBooking.slotno = bookingList[i].slotno;
            myBooking.date = t;
            bookingList[i] = myBooking;
            counter++;
        }
        slot mySlot;
        int fd = open("SlotFile", O_CREAT | O_RDONLY, 0644);
        if (!read(fd, &mySlot, sizeof(slot)))
        {
            close(fd);
            initializeAllSlots();
            fd = open("SlotFile", O_CREAT | O_RDONLY, 0644);
        }
        for (int d = NUMDAYS - diff; d < NUMDAYS; d++)
        {
            for (int s = 0; s < NUMSLOTS; s++)
            {
                slotList[d][s].courtsLeft = NUMCOURTS;
            }
        }
        close(fd);
    }
    else
    {
        initializeAllBookings();
        int i = 0;
        int total = NUMDAYS * NUMSLOTS * NUMCOURTS;
        lseek(fd, 0, SEEK_SET);
        while (i < total && read(fd, &bookingList[i], sizeof(booking)) == sizeof(booking))
        {
            i++;
        }
    }
    close(fd);
}

void syncSlotsFromBookings()
{
    for (int d = 0; d < NUMDAYS; d++)
    {
        for (int s = 0; s < NUMSLOTS; s++)
        {
            slotList[d][s].slotno = s;
            slotList[d][s].courtsLeft = NUMCOURTS;
        }
    }

    int total = NUMDAYS * NUMSLOTS * NUMCOURTS;
    for (int i = 0; i < total; i++)
    {
        if (bookingList[i].id != 0)
        {
            int day = i / (NUMSLOTS * NUMCOURTS);
            int slotNumber = (i % (NUMSLOTS * NUMCOURTS)) / NUMCOURTS;
            if (slotList[day][slotNumber].courtsLeft > 0)
            {
                slotList[day][slotNumber].courtsLeft--;
            }
        }
    }
}

void saveSlots()
{
    struct flock lock;
    lock.l_type = F_WRLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = 0;
    int fd = open("SlotFile", O_CREAT | O_WRONLY, 0644);
    fcntl(fd, F_SETLKW, &lock);
    for (int i = 0; i < NUMDAYS; i++)
    {
        for (int j = 0; j < NUMSLOTS; j++)
        {
            write(fd, &slotList[i][j], sizeof(slot));
        }
    }
    lock.l_type = F_UNLCK;
    fcntl(fd, F_SETLK, &lock);
    close(fd);
}

void saveBookings()
{
    struct flock lock;
    lock.l_type = F_WRLCK;
    lock.l_whence = SEEK_SET;
    lock.l_start = 0;
    lock.l_len = 0;
    int fd = open("BookingFile", O_CREAT | O_WRONLY, 0644);
    fcntl(fd, F_SETLKW, &lock);
    for (int i = 0; i < NUMDAYS; i++)
    {
        for (int j = 0; j < NUMSLOTS; j++)
        {
            for (int k = 0; k < NUMCOURTS; k++)
            {
                write(fd, &bookingList[BOOKING_IDX(i, j, k)], sizeof(booking));
            }
        }
    }
    lock.l_type = F_UNLCK;
    fcntl(fd, F_SETLK, &lock);
    close(fd);
}

void saverFunction()
{
    while (1)
    {
        pthread_mutex_lock(&globalMutex);
        saveSlots();
        saveBookings();
        printf("Saved automatically after 5 seconds\n");
        pthread_mutex_unlock(&globalMutex);
        sleep(5);
    }
}
