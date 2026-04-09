#include <stdio.h>
#include "funcs.h"

int main(){

    FILE *fptr;

    fptr = fopen("L3File","w");

    float surface,volume = 0.0;
    float x[8]; // sum is 10880159.0039267

    //Surface and Volume of SPHERE.
    float sphereRadius = 0.0;
    printf("Radius of sphere: ");
    scanf("%f",&sphereRadius);

    sphere(sphereRadius,&surface,&volume);
    printf("Surface: %f Volume: %f \n",surface,volume);
    fprintf(fptr,"Surface Area of Sphere: %f \nVolume of Sphere: %f\n",surface,volume);

    //Volume of Cylinder.
    float cylRadius,cylHeight = 0.0;
    printf("Radius of Cylinder: ");
    scanf("%f",&cylRadius);
    printf("Height of Cylinder: ");
    scanf("%f",&cylHeight);

    float cylinderVolume = volCylinder(13.35,3.71);
    printf("Volume Of Cylinder: %f \n",cylinderVolume);
    fprintf(fptr,"Volume of Cylinder: %f\n",cylinderVolume);

    printf("Enter 8 numbers: ");
    for(int i = 0; i < 8; i++){
        scanf("%f",&x[i]);
    }

    printf("\nUNSORTED: ");
    fprintf(fptr,"\nUnsorted Array: ");
    for(int i = 0; i < sizeof(x)/sizeof(x[0]); i++){
        printf("%f, ", x[i]);
        fprintf(fptr,"%f, ",x[i]);
    }

    float sumOfArray = sumFloats(x);

    printf("\nSORTED: ");
    fprintf(fptr,"\nSorted Array: ");
    for(int i = 0; i < sizeof(x)/sizeof(x[0]); i++){
        printf("%f, ", x[i]);
        fprintf(fptr,"%f, ",x[i]);
    }

    printf("\nSum Of Array: %f\n",sumOfArray);
    fprintf(fptr,"\nSum Of Array: %f\n",sumOfArray);

    printf("\nSine: %f, %f, %f\n", sine(45),sine(36),sine(0.345));
    fprintf(fptr,"\nSine: %f, %f, %f", sine(45),sine(36),sine(0.345));

    fclose(fptr);

    return 0;
}