CFLAGS=-O0 -W -Wall -Wpedantic -g -ggdb


all: example

example: argv.c example.c
	$(CC) argv.c example.c -o argv_example $(CFLAGS)

clean:
	rm argv_example
