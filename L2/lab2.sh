#!/bin/bash 

EXE="Lab2"

CFLAGS="-Wall"

LD="gcc"

"$LD" "$CFLAGS" -c CntrlBrk.c calculateGross.c calculateTax.c

"$LD" -o "$EXE" CntrlBrk.o calculateGross.o calculateTax.o

chmod +x "$EXE"

rm -f *.o
