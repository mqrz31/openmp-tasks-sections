#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <stdint.h>
typedef struct {const double *a,*b; double *c; size_t inicio,fim;} Args;
static double agora(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec/1e9;}
static void *worker(void *p){Args *x=p;for(size_t i=x->inicio;i<x->fim;i++)x->c[i]=x->a[i]+x->b[i];return NULL;}
int main(int argc,char **argv) {
    if(argc!=3){fprintf(stderr,"Uso: %s <N> <num_threads>\n",argv[0]);return 1;}
    size_t n=(size_t)strtoull(argv[1],NULL,10);int p=atoi(argv[2]);
    if(n<1 || n>SIZE_MAX/sizeof(double) || p<1 || p>128){fprintf(stderr,"Parametros invalidos\n");return 1;}
    double *a=malloc(n*sizeof *a),*b=malloc(n*sizeof *b),*c=malloc(n*sizeof *c);
    pthread_t *ths=calloc((size_t)p,sizeof *ths);Args *params=calloc((size_t)p,sizeof *params);
    if(!a||!b||!c||!ths||!params){perror("alocacao");return 1;}
    for(size_t i=0;i<n;i++){a[i]=0.5*(double)(i%1000);b[i]=0.25*(double)(i%2000);}
    double inicio=agora();
    for(int i=0;i<p;i++) {
        params[i]=(Args){a,b,c,(n*(size_t)i)/(size_t)p,(n*(size_t)(i+1))/(size_t)p};
        if(pthread_create(&ths[i],NULL,worker,&params[i])){perror("pthread_create");return 1;}
    }
    for(int i=0;i<p;i++)pthread_join(ths[i],NULL);
    double tempo=agora()-inicio;
    int ok=1; double checksum=0;
    for(size_t i=0;i<n;i++) { if(c[i]!=a[i]+b[i])ok=0; checksum+=c[i]; }
    printf("Soma vetores: N=%zu | Threads=%d | Checksum=%.2f | %s | Tempo=%.6f s\n",n,p,checksum,ok?"CORRETO":"ERRO",tempo);
    free(a);free(b);free(c);free(ths);free(params);return ok?0:1;
}
