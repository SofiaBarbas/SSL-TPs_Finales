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
