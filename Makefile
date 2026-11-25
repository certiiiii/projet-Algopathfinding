CC = gcc
CFLAGS = -Wall -I.
TARGET = pathfinding
SRC = pathfinding.c library.c

all: $(TARGET)

$(TARGET): $(SRC) library.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all clean
