#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <math.h>
#include "randLib.h"

#define NUMITERATIONS 1234567L //long int constant

#define READ 0
#define WRITE 1

int main() {
    char lsMsg[100], navMsg[100]; //buffer for message
    int lsPipe[2], navPipe[2]; //pipes
    pid_t pLs, pNav;

    seedRandGen(); //Seed for rand

    if (pipe(lsPipe) == 0 && pipe(navPipe) == 0) {

        //life support
        pLs = fork();
        if (pLs == 0) {
            close(lsPipe[READ]);
            close(navPipe[READ]);

            //exponential distribution
            double gasTime = getRandExponential() * 5;
            sleep(gasTime);

            double enviromentTime = getRandExponential() * 4;
            sleep(enviromentTime);

            sprintf(lsMsg, "Life support adjustment completed... Time elapsed: %.2f seconds", gasTime + enviromentTime);
            write(lsPipe[WRITE], lsMsg, sizeof(lsMsg));
            close(lsPipe[WRITE]);
            close(navPipe[WRITE]);

            return 0;
        }

        //navigation
        pNav = fork();
        if (pNav == 0) {

            close(lsPipe[READ]);
            close(lsPipe[WRITE]);
            close(navPipe[READ]);

            //UNiform distribution
            double navigationTime = getRandFloat() * 6;
            sleep(navigationTime);

            sprintf(navMsg, "Navigation adjustment completed... Time Elapsed: %.2f seconds", navigationTime);
            write(navPipe[WRITE], navMsg, sizeof(navMsg));
            close(navPipe[WRITE]);

            return 0;
        }
    }

    //parent
    close(lsPipe[WRITE]);
    close(navPipe[WRITE]);

    time_t startTime = time(NULL);

    read(lsPipe[READ], lsMsg, sizeof(lsMsg));
    printf("Time: %s Msg: %s\n\n", ctime(&startTime), lsMsg);
    read(navPipe[READ], navMsg, sizeof(navMsg));
    printf("Time: %s Msg: %s\n", ctime(&startTime), navMsg);

    close(lsPipe[READ]);
    close(navPipe[READ]);
    return 0;
}