#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include "randLib.h"

#define NUMITERATIONS 1234567L //long int constant

#define LS "lsPipe"
#define NAV "navPipe"

int main() {
    char lsMsg[100], navMsg[100];
    pid_t pLs, pNav;
    int lsPipe, navPipe;

    seedRandGen();

    //named pipes
    mkfifo(LS, 0666);
    mkfifo(NAV, 0666);

    //life support
    pLs = fork();
    if (pLs == 0) {
        while (1) {

            lsPipe = open(LS, O_WRONLY);

            //exponential distribution
            double gasTime = getRandExponential() * 5;
            sleep(gasTime);

            double enviromentTime = getRandExponential() * 4;
            sleep(enviromentTime);
            //

            sprintf(lsMsg, "Life support adjustment completed... Time elapsed: %.2f sec", gasTime + enviromentTime);
            write(lsPipe, lsMsg, sizeof(lsMsg));

            close(lsPipe);

            sleep(30);
        }

        return 0;
    }

    //navigation
    pNav = fork();
    if (pNav == 0) {
        while (1) {
            navPipe = open(NAV, O_WRONLY);

            //uniform distribution
            double navigationTime = getRandFloat() * 6;
            sleep(navigationTime);

            sprintf(navMsg, "Navigation adjustment completed... Time elapsed: %.2f sec", navigationTime);
            write(navPipe, navMsg, sizeof(navMsg));

            close(navPipe);

            sleep(30);
        }

        return 0;
    }

    //parent
    int lsReadPipe, navReadPipe;
    char lsPipePath[256], navPipePath[256];

    sprintf(lsPipePath, "./%s", LS);
    sprintf(navPipePath, "./%s", NAV);

    lsReadPipe = open(lsPipePath, O_RDONLY);
    navReadPipe = open(navPipePath, O_RDONLY);

    while (1) {
        //get start time
        time_t startTime = time(NULL);

        read(lsReadPipe, lsMsg, sizeof(lsMsg));
        printf("Time: %s Msg: %s\n", ctime(&startTime), lsMsg);

        read(navReadPipe, navMsg, sizeof(navMsg));
        printf("Time: %s Msg: %s\n\n", ctime(&startTime), navMsg);

        sleep(30);
    }

    close(lsReadPipe);
    close(navReadPipe);

    unlink("lsPipe");
    unlink("navPipe");
}
