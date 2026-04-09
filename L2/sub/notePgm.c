#include <stdio.h>
#include <stdlib.h>

int main(){

    char inputFile[20];
    char outputFile[20];

    printf("Enter Input File Name: ");
    scanf("%s",inputFile);
    printf("Enter Output File Name: ");
    scanf("%s",outputFile);

    FILE *fh_input;

    fh_input = fopen(inputFile,"r");
    if(fh_input == NULL){
        printf("Input file does not exist! Program Terminating... \n");
        exit(1);
    }

    FILE *fh_output;
    fh_output = fopen(outputFile,"w");


    char givenName[10]; //First name
    char surname[10]; //Last name
    float hoursWkd, payrate, gross;
    int lineKt = 0; //Line counter.
    int pageKt = 0; //Page counter.

    while(fscanf(fh_input,"%s %s %f %f",givenName,surname,&payrate,&hoursWkd) != EOF)
    {
        if(lineKt == 0 || lineKt == 5)
        {
            pageKt++;

            fprintf(fh_output,"\f\n\t\t\tACME Tools\t\t\tPage %d\n\n",pageKt);
            fprintf(fh_output,"%-10s %-10s %-10s %-10s %-10s\n\n","Given", "Surname", "Hours", "Pay-Rate", "Gross");

            lineKt = 0;
        }

        gross = payrate * hoursWkd;
        lineKt++;

        fprintf(fh_output,"%-10s %-10s %-10.2f %-10.2f %-10.2f \n", givenName, surname, hoursWkd, payrate, gross);
    }


    fclose(fh_input);
    fclose(fh_output);
    return 0;
}