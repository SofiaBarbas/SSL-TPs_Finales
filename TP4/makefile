# ---------------------------------------------
# Makefile
# ---------------------------------------------

# Nombre
TARGET = compilador

# Archivos fuente generados
PARSER_C = parser.c
PARSER_H = parser.h
LEX_C    = lex.yy.c

CC = gcc
CFLAGS = -std=c23 -Wall -Wextra

# Librerías necesarias para flex
LFLAGS = -lfl

all: $(TARGET)

# Parser con Bison
$(PARSER_C) $(PARSER_H): parser.y
	bison -d parser.y

# Scanner con Flex
$(LEX_C): scanner.l
	flex scanner.l

$(TARGET): $(PARSER_C) $(LEX_C)
	$(CC) $(CFLAGS) $(PARSER_C) $(LEX_C) -o $(TARGET) $(LFLAGS)

clean:
	rm -f $(TARGET) $(PARSER_C) $(PARSER_H) $(LEX_C)

distclean: clean
	rm -f $(TARGET)
