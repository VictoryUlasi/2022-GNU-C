#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CntrlBrk.h"

//FUNCTIONS
void initialization(FILE*,char[20],int*,int*,int*);
void calculatePayroll(FILE*,FILE*,int*,int*,int);
void newPage(int*,int*,FILE*,float*,float*,float*);
void closing(FILE*,int*,int*);

//VARIABLES
int FICA_LIMIT; //FICA LIMIT FOR CALCULATIONS
float FICA_RATE; //TAX RATE USED TO MULTIPLY
float pGross,pFica,pNet; //Page Totals
float rGross,rFica,rNet; //Report Totals
int recordsProcessed;

//Employee Data
char fName[11];
char lName[11];
char dept[11];
float ytd,grossPay,FICA_tax,netPay;
int emp_num;

int main(){

    char inputFile[20]; //Store Input File Name
    char outputFile[20]; //Store Output FIle Name

    printf("Enter Input File Name: ");
    scanf("%s",inputFile);
    printf("Enter Output File Name: ");
    scanf("%s",outputFile);

    FILE *fh_input;
    fh_input = fopen(inputFile,"r");
    if(fh_input == NULL){
        printf("Cant open FILE to read! \n");
        exit(1);
    }
    FILE *fh_output;
    fh_output = fopen(outputFile,"a");

    int lineKt = 0; //Line counter.
    int pageKt = 0; //Page counter.
    int maxLines = 0; //Max lines per page

    initialization(fh_output,outputFile, &lineKt, &pageKt,&maxLines);

    calculatePayroll(fh_input,fh_output,&lineKt,&pageKt,maxLines);

    closing(fh_output, &lineKt, &pageKt);

    //Close outputFile
    fclose(fh_output);

    return 0;
}

void initialization(FILE *fh_output,char outputFile[20], int *lineKt, int *pageKt,int *maxLines){

    //Close and reopen file in write mode
    fclose(fh_output);
    fh_output = fopen(outputFile,"w");

    // Cover Page
    fprintf(fh_output,"%53s \n","ACME Sports Inc.");
    fprintf(fh_output,"%64s\n","\"We are the best, you use the best!\"");

    *lineKt = 0;
    *pageKt = 1;
    printf("Max Lines Per Page: ");
    scanf("%d", maxLines);

    // First Page Heading
    fprintf(fh_output,"\n%-10s %-10s %-10s %-10s %10s %10s %10s %10s\n \n","Data-ID","Given","Surname","DEPT", "NEW YTD($)","GROSS($)","FICA Tax","NET($)");

    //Close and reopen file in append mode
    fclose(fh_output);
    fh_output = fopen(outputFile,"a");

}

void calculatePayroll(FILE *fh_input,FILE *fh_output,int *lineKt,int *pageKt, int maxLines){

    float hoursWorked,payrate;
    int xONCE = 1;
    char tempDept[11];

    while(fscanf(fh_input,"%d %s %s %s %f %f %f",&emp_num,fName,lName,dept,&ytd,&payrate,&hoursWorked) != EOF)
    {

        grossPay = calculateGross(payrate, hoursWorked);
        FICA_tax = calculateTax(grossPay,ytd);
        netPay =  grossPay - FICA_tax;

        //On first run set tempDept = dept for department breaks
        if(xONCE == 1)
        {
            strcpy(tempDept,dept);
            xONCE = 0;
        }

        //Create a new page if departments are diffrent or Line Limit reached
        if(*lineKt == maxLines || strcmp(tempDept,dept) != 0)
        {
            newPage(pageKt,lineKt,fh_output,&pGross,&pFica,&pNet);
            fprintf(fh_output,"\f%45s \n","ACME."); // (\f) Form feed
            fprintf(fh_output,"\n%-10s %-10s %-10s %-10s %10s %10s %10s %10s\n \n","Data-ID","Given","Surname","DEPT", "NEW YTD($)","GROSS($)","FICA Tax","NET($)");
            strcpy(tempDept,dept);           
        }
        
        //Add to page totals
        pGross += grossPay;
        pFica += FICA_tax;
        pNet += netPay;
        
        //Print detail Line
        fprintf(fh_output,"%-10d %-10s %-10s %-10s $%10.2f $%10.2f $%10.2f $%10.2f \n", emp_num,fName, lName, dept, ytd, grossPay, FICA_tax, netPay);
        (*lineKt)++;

    }
    
    //Close inputFile
    fclose(fh_input);
}

void newPage(int *pageKt,int *lineKt,FILE *fh_output,float *pGross,float *pFica,float *pNet){

    //Print page totals and end of page line
    fprintf(fh_output,"\n%10s $%52.2f $%10.2f $%10.2f \n %42s %d\n","Page Totals:",*pGross,*pFica,*pNet,"Page",*pageKt);
    fprintf(fh_output,"--------------------------------------------------------------------------------------- \n \n"); //For visual effect

    //Add to report totals
    recordsProcessed += *lineKt;
    rGross += *pGross;
    rFica += *pFica;
    rNet += *pNet;

    //Reset line count and page sums 
    //Then increment page count
    *lineKt = 0;
    *pGross = *pNet = *pFica = 0;
    (*pageKt)++;

}

void closing(FILE *fh_output,int *lineKt,int *pageKt){
    
    //Finish Last Page
    newPage(pageKt,lineKt,fh_output,&pGross,&pFica,&pNet);

    //Print report summary
    fprintf(fh_output,"%50s","REPORT SUMMARY \n");
    fprintf(fh_output,"\n%-20s%d","Records Processed:",recordsProcessed);
    fprintf(fh_output,"\n%-20s%.2f","Total Gross:",rGross);
    fprintf(fh_output,"\n%-20s%.2f","Total Net:",rNet);
    fprintf(fh_output,"\n%-20s%.2f","Total FICA:",rFica);
    fprintf(fh_output,"\n%42s %d","Page",*pageKt);
    
}