CC = gcc
CFLAGS = -Wall -Wextra -I.
TARGET = pathfinding
SRC = pathfinding.c library.c

all: $(TARGET)

$(TARGET): $(SRC) library.h
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

re: clean all
.PHONY: all clean re
