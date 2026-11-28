CC=gcc
CFLAGS=-O2 -Wall -Wextra -std=c11
all: pipes_palindromo memoria_palindromo memoria_inverter
pipes_palindromo: pipes_palindromo.c
	$(CC) $(CFLAGS) -o $@ $<
memoria_palindromo: memoria_palindromo.c
	$(CC) $(CFLAGS) -o $@ $<
memoria_inverter: memoria_inverter.c
	$(CC) $(CFLAGS) -o $@ $<
clean:
	rm -f pipes_palindromo memoria_palindromo memoria_inverter
.PHONY: all clean
