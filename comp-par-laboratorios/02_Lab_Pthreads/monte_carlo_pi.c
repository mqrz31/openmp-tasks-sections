#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <stdint.h>
typedef struct { unsigned long long n,acertos; unsigned int seed; } Args;
static double agora(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static void *worker(void *p) {
    Args *a=p;
    unsigned int seed=a->seed;
    unsigned long long total=0;
    for(unsigned long long i=0;i<a->n;i++) {
        double x=(double)rand_r(&seed)/RAND_MAX;
        double y=(double)rand_r(&seed)/RAND_MAX;
        if(x*x+y*y<=1.0)total++;
    }
    a->acertos=total;
    return NULL;
}
int main(int argc,char **argv) {
    if(argc!=3){fprintf(stderr,"Uso: %s <N> <num_threads>\n",argv[0]);return 1;}
    unsigned long long n=strtoull(argv[1],NULL,10);
    int p=atoi(argv[2]);
    if(n<1||p<1||p>128){fprintf(stderr,"Parametros invalidos\n");return 1;}
    pthread_t *ths=calloc((size_t)p,sizeof *ths);
    Args *args=calloc((size_t)p,sizeof *args);
    if(!ths||!args){perror("calloc");return 1;}
    double inicio=agora();
    for(int i=0;i<p;i++) {
        args[i].n = n/(unsigned long long)p + ((unsigned long long)i < n%(unsigned long long)p);
        args[i].seed=(unsigned int)(1234567u+8191u*(unsigned int)i);
        if(pthread_create(&ths[i],NULL,worker,&args[i])){perror("pthread_create");return 1;}
    }
    unsigned long long acertos=0;
    for(int i=0;i<p;i++){pthread_join(ths[i],NULL);acertos+=args[i].acertos;}
    printf("Monte Carlo: N=%llu | Threads=%d | Pi=%.9f | Acertos=%llu | Tempo=%.6f s\n",
           n,p,4.0*(double)acertos/n,acertos,agora()-inicio);
    free(ths);free(args);return 0;
}
