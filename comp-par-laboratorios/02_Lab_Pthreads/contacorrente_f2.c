#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <pthread.h>
#include <time.h>
#ifndef NUM_OPERACOES
#define NUM_OPERACOES 50000000L
#endif
static double saldo = 1000.0;
static pthread_mutex_t mutex_saldo=PTHREAD_MUTEX_INITIALIZER;
static double agora(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec+t.tv_nsec/1e9; }
static void *depositos(void *arg) {
    (void)arg;
    for(long i=0;i<NUM_OPERACOES;i++) {
        pthread_mutex_lock(&mutex_saldo); saldo+=5.0; pthread_mutex_unlock(&mutex_saldo);
    }
    return NULL;
}
static void *saques(void *arg) {
    (void)arg;
    for(long i=0;i<NUM_OPERACOES;i++) {
        pthread_mutex_lock(&mutex_saldo); saldo-=2.0; pthread_mutex_unlock(&mutex_saldo);
    }
    return NULL;
}
int main(void) {
    pthread_t t1,t2;
    double inicio=agora();
    if (pthread_create(&t1,NULL,depositos,NULL) || pthread_create(&t2,NULL,saques,NULL)) {
        fprintf(stderr,"Erro em pthread_create\n"); return 1;
    }
    pthread_join(t1,NULL); pthread_join(t2,NULL);
    double tempo=agora()-inicio;
    double esperado=1000.0+NUM_OPERACOES*3.0;
    printf("[Fase 2 - Mutex] Saldo final: %.2f | Esperado: %.2f | Tempo: %.6f s | %s\n",
           saldo,esperado,tempo,saldo==esperado?"CORRETO":"ERRO");
    pthread_mutex_destroy(&mutex_saldo);
    return saldo==esperado?0:1;
}
