TARGET = compilador
#Compilador
CC = gcc

#Opciones de Compilador
CFLAGS = -g -Wall -pedantic-errors -D_GNU_SOURCE -Wno-switch -std=c23
LFLAGS =

GEN_SOURCES = parser.c parser.h scanner.c scanner.h
SOURCES = main.c parser.c scanner.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

parser.c parser.h: parser.y
	bison -d parser.y

#el scanner (scanner.c y scanner.h) se genera a partir de scanner.l y depende del parser.h (para las definiciones de tokens)
scanner.c scanner.h: scanner.l parser.h
	flex scanner.l #por medio de flex se arma las fuentes del scanner

main.o: main.c parser.h
parser.o: parser.c scanner.h
scanner.o: scanner.c parser.h

clean:
	rm -f $(TARGET) $(OBJECTS) $(GEN_SOURCES)



