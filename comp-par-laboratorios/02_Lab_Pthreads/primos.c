#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <pthread.h>
#include <stdatomic.h>
#include <time.h>
#define CHUNK 256u
static atomic_ullong proximo;
static unsigned long long limite;
static int eh_primo(unsigned long long n) {
    if(n<2)return 0;
    if(n%2==0)return n==2;
    for(unsigned long long d=3;d<=n/d;d+=2) if(n%d==0)return 0;
    return 1;
}
static double agora(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9; }
static void *worker(void *arg) {
    unsigned long long *resultado=arg;
    unsigned long long local=0;
    for(;;) {
        unsigned long long a=atomic_fetch_add(&proximo, CHUNK);
        if(a>limite) break;
        unsigned long long b=a+CHUNK-1;
        if (b>limite) b=limite;
        for(unsigned long long i=a;i<=b;i++) local+=eh_primo(i);
    }
    *resultado=local;
    return NULL;
}
int main(int argc,char **argv) {
    if(argc!=3){fprintf(stderr,"Uso: %s <K> <num_threads>\n",argv[0]);return 1;}
    limite=strtoull(argv[1],NULL,10);
    int p=atoi(argv[2]);
    if(limite<2||p<1||p>128){fprintf(stderr,"Parametros invalidos\n");return 1;}
    pthread_t *threads=calloc((size_t)p,sizeof *threads);
    unsigned long long *parciais=calloc((size_t)p,sizeof *parciais);
    if(!threads||!parciais){perror("calloc");return 1;}
    atomic_store(&proximo,2);
    double inicio=agora();
    for(int i=0;i<p;i++) if(pthread_create(&threads[i],NULL,worker,&parciais[i])){perror("pthread_create");return 1;}
    unsigned long long total=0;
    for(int i=0;i<p;i++){pthread_join(threads[i],NULL);total+=parciais[i];}
    printf("Primos: K=%llu | Threads=%d | Total=%llu | Tempo=%.6f s\n",limite,p,total,agora()-inicio);
    free(threads); free(parciais); return 0;
}
