#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int array_size;
int FICA_LIMIT; //FICA LIMIT FOR CALCULATIONS
float FICA_RATE; //TAX RATE USED TO MULTIPLY

int readLines(char x[20]);
void readFile(char x[20]);
void calculateFile();
void printFile(char x[20]);

struct employee{
    char dept[11];
	char fName[11];
	char lName[11];
	float ytd,pay_rate,hours,gross,tax,net;
	int num;
};

struct employee *emp;

int main(){

    char inputFile[20];
    char outputFile[20];

    printf("Enter Input File Name: ");
    scanf("%s",inputFile);
    printf("Enter Output File Name: ");
    scanf("%s",outputFile);

    array_size = readLines(inputFile);

    emp = calloc(array_size,sizeof(struct employee));
    if(emp == NULL){
		printf("Error! Array Not Allocated!");
		return 1;
	}

    readFile(inputFile);
    calculateFile();
   // printf("%f %f",emp[1].gross,emp[1].tax);
    printFile(outputFile);

    free(emp);
    return 0;
}

int readLines(char inputFile[20]){
    FILE *fh_input;

    // READ THE FICA RATE AND LIMIT AND STORE IT IN GLOBAL VARIABLES.

    fh_input = fopen("FICA_Numbers.txt","r");
    if(fh_input == NULL){
        printf("Error Opening File \n");
        exit(1);
    }

    char line[100];
	char junkString[30];
	

	fgets(line,100,fh_input);
	sscanf(line,"%s %f",junkString,&FICA_RATE);

	if(strcmp("FICA_RATE:",junkString))
	{
		printf("Couldn't Read FICA rate!\n");
		exit(1);
	}

	fgets(line,100,fh_input);
	sscanf(line,"%s %d",junkString,&FICA_LIMIT);

	if(strcmp("FICA_LIMIT:",junkString))
	{
		printf("Couldn't Read FICA Limit!\n");
		exit(1);
	}

	FICA_RATE /= 100;

	fclose(fh_input);
    
    // READ HOW MANY LINES IN INPUT FILE AND DYNAMICALLY ALLOCATE SPACE.

    int lines = 0;
    char ch[256];

    fh_input = fopen(inputFile,"r");
    if(fh_input == NULL){
        printf("Error Opening File \n");
        exit(1);
    }

    while(fgets(ch,256,fh_input))
    {
        lines++;
    }
    
    fclose(fh_input);

    return lines;
}

void readFile(char inputFile[20]){  //READS FILE AND GETS DATA USING SSCAN AND STORES IN Employee Struct
    FILE *fh_input;

    char ch[256];

    fh_input = fopen(inputFile,"r");

    if(fh_input == NULL){
        printf("Error Opening File \n");
        exit(1);
    }

    for(int i = 0 ; i < array_size; i++)
    {
        fgets(ch,256, fh_input);
        sscanf(ch,"%d %s %s %s %f %f %f",&emp[i].num,emp[i].fName,emp[i].lName,emp[i].dept,&emp[i].ytd,&emp[i].pay_rate,&emp[i].hours);

    }

    fclose(fh_input);
}

void calculateFile(){ // CALCULATES TAX AND GROSS AND STORES IN STRUCT

    for(int i = 0; i < array_size; i++){
        emp[i].gross = emp[i].pay_rate * emp[i].hours;
    }

    for(int i = 0; i < array_size; i++){

		if(emp[i].ytd < FICA_LIMIT){
			if((emp[i].ytd + emp[i].gross) <= FICA_LIMIT){
				emp[i].tax = emp[i].gross * FICA_RATE;
			}else{
				emp[i].tax = (FICA_LIMIT - emp[i].ytd) * FICA_RATE;
			}
		}

	}

    for(int i = 0; i < array_size; i++){
        emp[i].net = emp[i].gross - emp[i].tax;
    }
}

void printFile(char outputFile[20]){
    FILE *fh_output;

    fh_output = fopen(outputFile, "w");
    char stringsArr[][40] = {"Emp. No.","Given","Surname","NEW YTD($)","GROSS($)","FICA Tax","NET($)"};

    fprintf(fh_output,"%26s %s\n","","ACME Sports Inc.");
    fprintf(fh_output,"%55s\n","\"We are the best, you use the best!\"");
    printf("%ld %ld",sizeof("ACME Sports Inc."),sizeof("\"We are the best, you use the best!\""));

	fprintf(fh_output,"\n%-10s %-10s %-10s %10s %10s %10s %10s\n \n",stringsArr[0],stringsArr[1],stringsArr[2],stringsArr[3],stringsArr[4],stringsArr[5],stringsArr[6]);

    for(int i = 0; i < array_size; i++)
    {
        fprintf(fh_output,"%-10d %-10s %-10s %10.2f %10.2f %10.2f %10.2f \n",emp[i].num,emp[i].fName,emp[i].lName,emp[i].ytd,emp[i].gross,emp[i].tax,emp[i].net); 
    }

    fclose(fh_output);
}