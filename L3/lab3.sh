#!/bin/bash 

CFLAGS="-Wall"

LD="gcc"

LINKS= "-lm"

"$LD" -c main.c functions.c

ar cru myFunctions.a functions.o

"$LD" -o Lab3 main.o -L. -l:myFunctions.a -lm

chmod +x Lab3

rm -f *.o *.a
