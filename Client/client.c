#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/select.h>
#include <time.h>

#include "client.h"

int main()
{
    struct sockaddr_in serv;
    int sd = socket(AF_INET, SOCK_STREAM, 0);
    serv.sin_family = AF_INET;
    serv.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    serv.sin_port = htons(PORT);
    if (connect(sd, (struct sockaddr *)&serv, sizeof(serv)) < 0)
    {
        perror("connect");
        return 1;
    }
    printf("1 Admin\n");
    printf("2 Guest\n");
    char buffer[100];
    fgets(buffer, sizeof(buffer), stdin);
    char *end;
    int role = strtol(buffer, &end, 10);

    while (end == buffer || role < 1 || role > 2)
    {
        printf("Invalid input\n");
        fgets(buffer, sizeof(buffer), stdin);
        role = strtol(buffer, &end, 10);
    }
    write(sd, &role, sizeof(int));
    if (role == 1)
    {
        printf("Enter password\n");
        char password[20] = {0};
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';
        write(sd, password, sizeof(password));
        int result;
        read(sd, &result, sizeof(int));
        if (!result)
        {
            printf("Incorrect password\n");
            close(sd);
            return 0;
        }
        else printf("Logged in as admin successfully\n");

        printf("1 View All Bookings\n");
        printf("2 Block Court\n");
        char buffer[100];
        fgets(buffer, sizeof(buffer), stdin);
        char *end;
        int command = strtol(buffer, &end, 10);

        while (end == buffer || command < 1 || command > 2)
        {
            printf("Invalid input\n");
            fgets(buffer, sizeof(buffer), stdin);
            command = strtol(buffer, &end, 10);
        }

        write(sd, &command, sizeof(int));

        int bookingThere = 0;
        if (command == 1)
        {
            int numSlots, timeMapping, numCourts, numDays;
            read(sd, &numDays, sizeof(int));
            read(sd, &numSlots, sizeof(int));
            read(sd, &timeMapping, sizeof(int));
            read(sd, &numCourts, sizeof(int));
            booking myBooking;
            int counter = 0;
            for (int i = 0; i < numDays; i++)
            {
                for (int j = 0; j < numSlots; j++)
                {
                    for (int k = 0; k < numCourts; k++)
                    {
                        int signal;
                        read(sd, &signal, sizeof(int));
                        if (signal)
                        {
                            booking myBooking;
                            counter++;
                            read(sd, &myBooking, sizeof(booking));
                            printf("Booking number: %d\n", counter);
                            printf("Date:           %02d-%02d-%04d\n", myBooking.date.tm_mday, myBooking.date.tm_mon + 1, myBooking.date.tm_year + 1900);
                            printf("Slot number:    %d\n", myBooking.slotno + 1);
                            printf("User ID:        %d\n", myBooking.id);
                            printf("User Name:      %s\n", myBooking.name);
                            printf("User Phone No.: %s\n", myBooking.phoneno);
                            bookingThere = 1;
                        }
                        else continue;
                    }
                }
            }
            if (!bookingThere) printf("No bookings have been made so far\n");
        }
        if (command == 2)
        {
            bookSlot(sd, 1);
        }
    }
    if (role == 2)
    {
        printf("1 Book slot\n");
        printf("2 View booking\n");
        printf("3 Cancel Booking\n");
        printf("4 Exit\n");

        char buffer[100];
        fgets(buffer, sizeof(buffer), stdin);
        char *end;
        int command = strtol(buffer, &end, 10);

        while (end == buffer || command < 1 || command > 4)
        {
            printf("Invalid input\n");
            fgets(buffer, sizeof(buffer), stdin);
            command = strtol(buffer, &end, 10);
        }

        write(sd, &command, sizeof(int));
        if (command == 4) return 0;
        if (command == 1)
        {
            bookSlot(sd, 2);
        }
        if (command == 2)
        {
            printf("Enter your ID\n");
            char buffer[100];
            fgets(buffer, sizeof(buffer), stdin);
            char *end;
            int id = strtol(buffer, &end, 10);

            while (end == buffer || id < 1 || id >= 1000000)
            {
                printf("Invalid input\n");
                fgets(buffer, sizeof(buffer), stdin);
                id = strtol(buffer, &end, 10);
            }
            int numSlots, timeMapping, numCourts, numDays;
            read(sd, &numDays, sizeof(int));
            read(sd, &numSlots, sizeof(int));
            read(sd, &timeMapping, sizeof(int));
            read(sd, &numCourts, sizeof(int));
            int total = numDays * numSlots * numCourts;
            booking *bookingList = malloc(total * sizeof(booking));
            read(sd, bookingList, total * sizeof(booking));
            int idFound = 0;
            for (int i = 0; i < total; i++)
            {
                if (bookingList[i].id == id)
                {
                    printf("Booking details:\n");
                    printf("Customer ID: %d\n", bookingList[i].id);
                    printf("Date: %02d-%02d-%04d\n", bookingList[i].date.tm_mday, bookingList[i].date.tm_mon + 1, bookingList[i].date.tm_year + 1900);
                    printf("Time slot: %02d:00 - %02d:00\n", (timeMapping + bookingList[i].slotno + 1) % 24, (timeMapping + bookingList[i].slotno + 2) % 24);
                    printf("Customer name: %s\n", bookingList[i].name);
                    printf("Customer phoneno: %s\n", bookingList[i].phoneno);
                    idFound = 1;
                    break;
                }
            }
            if (!idFound)
            {
                printf("Invalid ID\n");
            }
            free(bookingList);
        }
        if (command == 3)
        {
            printf("Enter your ID\n");
            char buffer[100];
            fgets(buffer, sizeof(buffer), stdin);
            char *end;
            int id = strtol(buffer, &end, 10);

            while (end == buffer || id < 1 || id >= 1000000)
            {
                printf("Invalid input\n");
                fgets(buffer, sizeof(buffer), stdin);
                id = strtol(buffer, &end, 10);
            }
            int numSlots, timeMapping, numCourts, numDays;
            read(sd, &numDays, sizeof(int));
            read(sd, &numSlots, sizeof(int));
            read(sd, &timeMapping, sizeof(int));
            read(sd, &numCourts, sizeof(int));
            int total = numDays * numSlots * numCourts;
            booking *bookingList = malloc(total * sizeof(booking));
            read(sd, bookingList, total * sizeof(booking));
            int idFound = 0;
            for (int i = 0; i < total; i++)
            {
                if (bookingList[i].id == id)
                {
                    bookingList[i].id = 0;
                    bookingList[i].name[0] = '\0';
                    bookingList[i].phoneno[0] = '\0';
                    idFound = 1;
                    write(sd, &i, sizeof(int));
                    printf("Booking deleted successfully\n");
                    break;
                }
            }
            if (!idFound)
            {
                printf("Invalid ID\n");
            }
            free(bookingList);
        }
    }
    close(sd);
}
