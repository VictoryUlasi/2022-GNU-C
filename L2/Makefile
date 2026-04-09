SOURCES = CntrlBrk.c calculateGross.c calculateTax.c

EXE = Lab2

CFLAGS = -Wall

LD = gcc

OBJECTS = $(SOURCES:%.c=%.o)

default: all

.PHONY: all
all: $(EXE)

$(EXE): $(OBJECTS)
	@$(LD) -o $(EXE) $(OBJECTS)
	@echo "Object Files Linked..."
	@echo "$(EXE) Created!"
	
$(OBJECTS): $(SOURCES)
	@$(LD) $(CFLAGS) -c $^
	@echo "Object Files Created..."

.PHONY: clean
clean:
	@-rm -f $(OBJECTS)
	@echo "Object Files Cleaned!"
	
calculateTax.o: calculateTax.c
calculateGross.o: calculateGross.c
CntrlBrk.o: CntrlBrk.c CntrlBrk.h
