CC = gcc
CFLAGS = -Wall -Wextra -std=c11 $(shell pkg-config --cflags raylib)
LIBS = $(shell pkg-config --libs raylib)

TARGET = game
SRC = test.c
OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET) $(LIBS) -lm

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)

.PHONY: all run clean

