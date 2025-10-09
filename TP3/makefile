## Compilador
#CC = gcc

## Opciones del compilador
#CFLAGS = -g -Wall -c -pedantic-errors -std=c2x

##Objetivos
#.PHONY: all clean run

#all: programaParser

#programaParser : main.o scanner.o parser.o
#	$(CC) main.o scanner.o parser.o -o programaParser

#main.o : main.c parser.h scanner.h
#	$(CC) $(CFLAGS) main.c parser.h scanner.h -o main.o

#scanner.o : scanner.c scanner.h 
#	$(CC) $(CFLAGS) scanner.c -o scanner.o

#parser.o : parser.c parser.h
#	$(CC) $(CFLAGS) parser.c -o parser.o

#clean:
#	 rm -f programaParser *.o

#run: programaParser
#	./programaParser
#

CC      := gcc
CSTD    := -std=c11
CWARN   := -Wall -Wextra -Wpedantic
CDBG    := -g
COPT    := -O2

CFLAGS  := $(CSTD) $(CWARN) $(CDBG)
LDFLAGS :=

BIN     := mini
SRC     := main.c parser.c scanner.c
OBJ     := $(SRC:.c=.o)

.PHONY: all clean run release

all: $(BIN)

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(BIN)
	./$(BIN) $(ARGS)

release: CFLAGS := $(CSTD) $(CWARN) $(COPT)
release: clean all

clean:
	rm -f $(OBJ) $(BIN)
