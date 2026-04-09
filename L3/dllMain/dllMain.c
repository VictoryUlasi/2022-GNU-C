#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "funcs.h"

int main(){

    FILE *fptr;
    fptr = fopen("L3File","w");

    //DLL
    void *handle;
    char *err;

    void (*sphere_d)();
    float(*volCylinder_d)();
    float(*sumFloats_d)();
    double(*sine_d)();

    handle = dlopen("./myLibrary.so", RTLD_LAZY);
    if( handle == (void*)0 ) {
        fputs( dlerror( ), stderr );
        exit( -1 );
    }

    sphere_d = dlsym(handle,"sphere");
    err = dlerror();
    if(err != NULL){
        fputs(err,stderr);
        exit(-1);
    }
    
    volCylinder_d = dlsym(handle,"volCylinder");
    err = dlerror();
    if(err != NULL){
        fputs(err,stderr);
        exit(-1);
    }

    sumFloats_d = dlsym(handle,"sumFloats");
    err = dlerror();
    if(err != NULL){
        fputs(err,stderr);
        exit(-1);
    }

    sine_d = dlsym(handle,"sine");
    err = dlerror();
    if(err != NULL){
        fputs(err,stderr);
        exit(-1);
    }

    //DLL END

    float surface,volume = 0.0;
    float x[8];

    //Surface and Volume of SPHERE.
    float sphereRadius = 0.0;
    printf("Radius of sphere: ");
    scanf("%f",&sphereRadius);

    (*sphere_d)(sphereRadius,&surface,&volume);
    printf("Surface: %f Volume: %f \n",surface,volume);
    fprintf(fptr,"Surface Area of Sphere: %f \nVolume of Sphere: %f\n",surface,volume);

    //Volume of Cylinder.
    float cylRadius,cylHeight = 0.0;
    printf("Radius of Cylinder: ");
    scanf("%f",&cylRadius);
    printf("Height of Cylinder: ");
    scanf("%f",&cylHeight);

    float cylinderVolume = (*volCylinder_d)(cylRadius,cylHeight);
    printf("Volume Of Cylinder: %f \n",cylinderVolume);
    fprintf(fptr,"Volume of Cylinder: %f\n",cylinderVolume);

    printf("Enter 8 numbers: ");
    for(int i = 0; i < 8; i++){
        scanf("%f",&x[i]);
    }

    printf("\nUnsorted Array: ");
    fprintf(fptr,"\nUnsorted Array: ");
    for(int i = 0; i < sizeof(x)/sizeof(x[0]); i++){
        printf("%f, ", x[i]);
        fprintf(fptr,"%f, ",x[i]);
    }

    float sumOfArray = (*sumFloats_d)(x);

    printf("\nSorted Array: ");
    fprintf(fptr,"\nSorted Array: ");
    for(int i = 0; i < sizeof(x)/sizeof(x[0]); i++){
        printf("%f, ", x[i]);
        fprintf(fptr,"%f, ",x[i]);
    }

    printf("\nSum Of Array: %f\n",sumOfArray);
    fprintf(fptr,"\nSum Of Array: %f\n",sumOfArray);

    printf("\nSine: %f, %f, %f\n", (*sine_d)(45),(*sine_d)(36),(*sine_d)(0.345));
    fprintf(fptr,"\nSine: %f, %f, %f", (*sine_d)(45),(*sine_d)(36),(*sine_d)(0.345));

    fclose(fptr);
    dlclose(handle);

    return 0;
}