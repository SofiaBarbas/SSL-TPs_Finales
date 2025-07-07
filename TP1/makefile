# Compilador
CC = gcc

# Opciones del compilador
CFLAGS = -g -Wall -c -pedantic-errors -std=c23

#Objetivos
.PHONY: all clean run

all: programa

#Compilacion del ejecutable
programa: main.o tabla.o conversion.o
	$(CC) main.o tabla.o conversion.o -o programa

#Compilacion de los archivos fuentes
main.o: main.c tabla.h
	$(CC) $(CFLAGS) main.c -o main.o

tabla.o: tabla.c tabla.h
	$(CC) $(CFLAGS) tabla.c -o tabla.o

conversion.o: conversion.c conversion.h
	$(CC) $(CFLAGS) conversion.c -o conversion.o

clean:
	rm -f programa *.o *.i

run: programa
	./programa

