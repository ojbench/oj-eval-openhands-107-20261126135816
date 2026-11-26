CC = gcc
CFLAGS = -std=c11 -O2 -Wall

all: code

code: solution.c
	$(CC) $(CFLAGS) -o code solution.c

clean:
	rm -f code

.PHONY: all clean
