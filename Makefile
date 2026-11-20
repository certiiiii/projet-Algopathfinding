CC = gcc
CFLAGS = -Wall -I.     
TARGET = pathfinding
SRC = pathfinding.c library.c


all: 
    $(CC) $(CFLAGS) $(SRC) -o $(TARGET)


clean:
    rm -f $(TARGET)