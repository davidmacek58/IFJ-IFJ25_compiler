CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
TARGET=ifj25

SOURCE=$(wildcard *.c)
OBJECT=$(SOURCE:.c=.o)

all:
	$(CC) $(CFLAGS) -c *.c
	$(CC) $(CFLAGS) *.o -o ifj25

clean:
	rm -f *.o ifj25

