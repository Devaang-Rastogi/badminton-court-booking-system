#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

#include "server.h"

pthread_mutex_t globalMutex;
volatile sig_atomic_t stop = 0;
int sd;

booking bookingList[NUMDAYS * NUMSLOTS * NUMCOURTS];
slot slotList[NUMDAYS][NUMSLOTS];

static void handler(int sig)
{
    stop = 1;
    close(sd);
}

int main()
{
    // initializeAllSlots();
    // initializeAllBookings();
    signal(SIGINT, handler);
    pthread_mutex_init(&globalMutex, NULL);
    pthread_t tid, saverThread;
    struct sockaddr_in serv, cli;
    sd = socket(AF_INET, SOCK_STREAM, 0);
    serv.sin_family = AF_INET;
    serv.sin_addr.s_addr = INADDR_ANY;
    serv.sin_port = htons(PORT);
    if (sd < 0) perror("socket");
    if (bind(sd, (struct sockaddr *)&serv, sizeof(serv)) < 0)
    {
        perror("bind");
        return 1;
    }
    if (listen(sd, 5) < 0)
    {
        perror("listen");
        return 1;
    }

    socklen_t len;
    loadSlots();
    loadBookings();
    syncSlotsFromBookings();

    pthread_create(&saverThread, NULL, (void *)saverFunction, NULL);
    pthread_detach(saverThread);
    while (!stop)
    {
        len = sizeof(cli);
        struct args *a = malloc(sizeof(struct args));
        if (a == NULL)
        {
            perror("malloc failed");
            continue;
        }
        a->sd = sd;
        int ns = accept(sd, (struct sockaddr *)&cli, &len);
        if (ns < 0)
        {
            if (stop) break;
            perror("accept");
            return 1;
        }
        a->ns = ns;
        int r = pthread_create(&tid, NULL, process_client, a);
        pthread_detach(tid);
    }
    pthread_mutex_lock(&globalMutex);
    saveSlots();
    saveBookings();
    printf("Work saved\n");
    pthread_mutex_unlock(&globalMutex);
    exit(0);
}
