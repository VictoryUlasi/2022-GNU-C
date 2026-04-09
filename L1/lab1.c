#include <stdio.h>
#include <string.h>
#include <stdlib.h>


//VARIABLES
#define NAME_LIMIT 11 //NUMBER OF CHARACTERS ALLOWED FOR NAME
int FICA_LIMIT; //FICA LIMIT FOR CALCULATIONS
float FICA_RATE; //TAX RATE USED TO MULTIPLY
float totalGross, totalFICA;

//FUNCTIONS
void readNumbers();
void getData(int array_size);
void printData(int array_size);
void calculateData(int array_size);

struct employee{
	char empFName[NAME_LIMIT];
	char empLName[NAME_LIMIT];
	float YTD,GROSS,TAX;
	int EMPNUM;
};

struct employee *emp;

int main(){

	readNumbers();

	int array_size;
	printf("How Many Employees?: ");
	scanf("%d",&array_size);

	emp = calloc(array_size, sizeof(struct employee));
	if(emp == NULL){
		printf("Error! Array Not Allocated!");
		exit(1);
	}
	
	getData(array_size);
	calculateData(array_size);
	printData(array_size);
	
	free(emp);
	return 0;
}

void readNumbers(){
	FILE *fh_input;
	fh_input = fopen("FICA_Numbers.txt","r");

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
}

void getData(int array_size){
	char termInput;
	

		for(int i = 0; i < array_size; i++){

			printf("\n");

			printf("Enter Employee's Name (First Last): ");
			scanf("%s", emp[i].empFName);
			scanf("%s", emp[i].empLName);

			printf("Enter Employee's Number: ");
			scanf(" %d",&emp[i].EMPNUM);
		
			printf("Enter YTD: ");
			scanf(" %f",&emp[i].YTD);
			
			printf("Enter Gross Income: ");
			scanf(" %f",&emp[i].GROSS);
			
			printf("\n");
			
			
		}
}

void calculateData(int array_size){

	for(int i = 0; i < array_size; i++){

		if(emp[i].YTD < FICA_LIMIT){
			if((emp[i].YTD+ emp[i].GROSS) <= FICA_LIMIT){
				emp[i].TAX = emp[i].GROSS * FICA_RATE;
			}else{
				emp[i].TAX = (FICA_LIMIT - emp[i].YTD) * FICA_RATE;
			}
		}
	
		totalFICA += emp[i].TAX;
		totalGross += emp[i].GROSS;

	}
}

void printData(int array_size){
	char stringsArr[][12] = {"Line No.","Emp. No.","Given","Surname","YTD($)","GROSS($)","FICA Tax","Total:"};

	printf("\n%-10s %-10s %-10s %-10s %10s %10s %10s\n \n",stringsArr[0],stringsArr[1],stringsArr[2],stringsArr[3],stringsArr[4],stringsArr[5],stringsArr[6]);

	for(int i = 0 ; i < array_size; i++){
	printf("%-10d %-10d %-10s %-10s %10.2f %10.2f %10.2f \n",i+1,emp[i].EMPNUM,emp[i].empFName,emp[i].empLName,emp[i].YTD,emp[i].GROSS,emp[i].TAX); 
	}
	printf("\n%50s %14.2f %10.2f",stringsArr[7],totalGross,totalFICA);
	printf("\n");
	
}
