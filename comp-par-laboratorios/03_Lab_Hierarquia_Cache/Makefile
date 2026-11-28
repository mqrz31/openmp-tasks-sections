CC=gcc
CFLAGS=-Wall -Wextra -std=c11
PTHREAD=-pthread
EXES=varredura_linha_O0 varredura_linha_O3 varredura_coluna_O0 varredura_coluna_O3 matmul_padrao_O0 matmul_padrao_O3 matmul_bloco_O0 matmul_bloco_O3 matmul_pthreads_O3 matmul_pthreads_bloco_O3
all: $(EXES)
%_O0: %.c matrizes.h
	$(CC) -O0 $(CFLAGS) $(if $(findstring pthreads,$<),$(PTHREAD),) $< -o $@ -lm
%_O3: %.c matrizes.h
	$(CC) -O3 $(CFLAGS) $(if $(findstring pthreads,$<),$(PTHREAD),) $< -o $@ -lm
clean:
	rm -f $(EXES)
.PHONY: all clean
