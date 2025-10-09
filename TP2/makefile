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


#Si o si hay que correr el makefile con la git bash sino me tira error 
# Compilador
CC = gcc

# Opciones del compilador
CFLAGS = -g -Wall -c -pedantic-errors -std=c2x

#Objetivos
.PHONY: all clean run

all: scanner_app

#Compilacion del ejecutable
scanner_app: main.o scanner.o
	$(CC) main.o scanner.o -o scanner_app

#Compilacion de los archivos fuentes
main.o: main.c scanner.h
	$(CC) $(CFLAGS) main.c -o main.o

scanner.o: scanner.c scanner.h
	$(CC) $(CFLAGS) scanner.c -o scanner.o

clean:
	rm -f scanner_app *.o salida.txt


run: scanner_app
	./scanner_app < entrada.txt > salida.txt