#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <time.h>
#ifndef NUM_OPERACOES
#define NUM_OPERACOES 50000000L
#endif
#define VALOR_DEPOSITO 5.0
#define VALOR_SAQUE 2.0
static volatile double saldo = 1000.0;
static double agora(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec / 1e9; }
int main(void) {
    double inicio = agora();
    for (long i = 0; i < NUM_OPERACOES; i++) saldo += VALOR_DEPOSITO;
    for (long i = 0; i < NUM_OPERACOES; i++) saldo -= VALOR_SAQUE;
    double tempo = agora() - inicio;
    double esperado = 1000.0 + NUM_OPERACOES * (VALOR_DEPOSITO - VALOR_SAQUE);
    printf("[Sequencial] Operacoes por tipo: %ld | Saldo final: %.2f | Esperado: %.2f | Tempo: %.6f s\n", (long)NUM_OPERACOES, saldo, esperado, tempo);
    return saldo == esperado ? 0 : 1;
}
