#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void sphere(float radius,float *surface, float *volume){
    *surface = 4 * M_PI * pow(radius,2);
    *volume = (4.0/3.0) * M_PI * pow(radius,3);
}

float volCylinder(float radius, float height){
    float volume;
    volume = M_PI * pow(radius,2) * height;
    return volume;
}

float sumFloats(float x[]){

    size_t size = sizeof(x);

    for(int i = 0 ; i < size; i++){
        for(int j = i+1; j < size; j++){
            float currNum;
            if(x[i] > x[j]){
                currNum = x[j];
                x[j] = x[i];
                x[i] = currNum;
            }
        }
    }

    float sum = 0;

    for(int k = 0 ; k<size; k++){
        sum += x[k];
    }

    return sum;
}

double sine(float angle){
    angle *= (M_PI / 180.0);
    int n = 1, sign = 1, count = 1;
    double result = 0;
    double prevResult = 0;
    double factorial = 1;

    while(n != 0){
        factorial = 1;

        for(int fCount = 1; fCount <= count; fCount++){
            factorial = factorial * fCount;
    }
        prevResult = result;
        result = result + sign *(pow(angle,count) / (double)factorial);

        n++;
        sign *= -1;
        count += 2;

        if(prevResult == result){ 
            break;
        }
    }
    return result;
}