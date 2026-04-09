#include <stdio.h>
#include <stdlib.h>
#include <string.h>

float calculateTax(float gross,float ytd)
{
    FILE *fh_input; 
    int FICA_LIMIT; //FICA LIMIT FOR CALCULATIONS
    float FICA_RATE; //TAX RATE USED TO MULTIPLY

    // READ THE FICA RATE AND LIMIT.
    fh_input = fopen("FICA_Numbers.txt","r");
    if(fh_input == NULL){
        printf("Error Opening File \n");
        exit(1);
    }

    char line[100];
	char junkString[30];
	
	fgets(line,100,fh_input);
	sscanf(line,"%s %f",junkString,&FICA_RATE);

	fgets(line,100,fh_input);
	sscanf(line,"%s %d",junkString,&FICA_LIMIT);

	fclose(fh_input);

    float tax = 0;
	FICA_RATE /= 100;

    if(ytd < FICA_LIMIT){
			if((ytd + gross) <= FICA_LIMIT){
				tax = gross * FICA_RATE;
			}else{
				tax = (FICA_LIMIT - ytd) * FICA_RATE;
			}
		}

    return tax;
}