CC=gcc
CFLAGS=-O2 -Wall -Wextra -std=c11 -pthread
EXES=contacorrente_seq contacorrente_f1 contacorrente_f2 primos monte_carlo_pi soma_vetores
all: $(EXES)
%: %.c
	$(CC) $(CFLAGS) $< -o $@
clean:
	rm -f $(EXES)
.PHONY: all clean
