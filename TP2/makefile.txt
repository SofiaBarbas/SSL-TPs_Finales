# Compilador
CC = gcc

# Opciones del compilador
CFLAGS = -g -Wall -c -pedantic-errors -std=c23

#Objetivos
.PHONY: all clean run

all: scanner_app

#Compilacion del ejecutable
scanner_app: main.o scannerV2.o
	$(CC) main.o scannerV2.o -o scanner_app

#Compilacion de los archivos fuentes
main.o: main.c scanner.h
	$(CC) $(CFLAGS) main.c -o main.o

scannerV2.o: scannerV2.c scanner.h
	$(CC) $(CFLAGS) scannerV2.c -o scannerV2.o

clean:
	rm -f scanner_app *.o

run: scanner_app
	./scanner_app < entrada.txt
