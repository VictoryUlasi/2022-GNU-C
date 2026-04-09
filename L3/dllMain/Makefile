SOURCES = dllMain.c 

LIB = functions.c

LIB_LINKS = -shared -fPIC

EXE = Lab3

CFLAGS = -Wall

LD = gcc

LINKS = -lm

OBJECTS = $(SOURCES:%.c=%.o)

LIBRARY = myLibrary.so

default: all

.PHONY: all
all: $(EXE)

$(EXE): $(OBJECTS) $(LIBRARY)
	@$(LD) -o $(EXE) $(OBJECTS) -ldl -L. -l:$(LIBRARY) $(LINKS)
	@echo "Object Files Linked..."
	@echo "$(EXE) Created!"
	
$(OBJECTS): $(SOURCES)
	@$(LD) $(CFLAGS) -c $^ 
	@echo "Object Files Created.."
	
$(LIBRARY): $(LIB)
	@$(LD) $(LIB_LINKS) -o myLibrary.so $^

.PHONY: clean
clean:
	@-rm -f $(OBJECTS) $(LIBRARY) $(EXE)
	@echo "Object Files Cleaned!"

functions.o: functions.c
main.o: main.c funcs.h
