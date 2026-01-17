# Compilador
CC = gcc

# Opciones del compilador (Incluye -c para compilar a objeto)
CFLAGS = -g -Wall -c -pedantic-errors -std=c2x

# Objetivos
.PHONY: all clean run

all: parser_app

# Linkeo del ejecutable
parser_app: main.o parser.o scanner.o
	$(CC) main.o parser.o scanner.o -o parser_app

# Compilacion de los archivos objetos
main.o: main.c scanner.h parser.h
	$(CC) $(CFLAGS) main.c -o main.o

scanner.o: scanner.c scanner.h parser.h
	$(CC) $(CFLAGS) scanner.c -o scanner.o

parser.o: parser.c parser.h scanner.h
	$(CC) $(CFLAGS) parser.c -o parser.o

clean:
	rm -f parser_app *.o

run: parser_app
	./parser_app < entradaok.txt