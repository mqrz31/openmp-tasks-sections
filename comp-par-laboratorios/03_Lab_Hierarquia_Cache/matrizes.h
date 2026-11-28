#ifndef MATRIZES_H
#define MATRIZES_H
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <time.h>
#include <math.h>

static inline double instante(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
}
static inline int parse_dim(const char *texto) {
    char *fim;
    long n = strtol(texto, &fim, 10);
    if (*fim || n <= 0 || n > 20000) { fprintf(stderr, "Dimensao invalida: %s\n", texto); exit(1); }
    if ((size_t)n > SIZE_MAX / (size_t)n / sizeof(double)) { fprintf(stderr,"Overflow\n"); exit(1); }
    return (int)n;
}
static inline double *alocar(int n, int zerar) {
    size_t qtd = (size_t)n * (size_t)n;
    double *ptr = zerar ? calloc(qtd, sizeof(*ptr)) : malloc(qtd * sizeof(*ptr));
    if (!ptr) { perror("alocar matriz"); exit(1); }
    return ptr;
}
static inline void inicializar(double *a, double *b, int n) {
    for (int i=0; i<n; i++) for (int j=0; j<n; j++) {
        a[(size_t)i*n+j]=(double)(i+j);
        b[(size_t)i*n+j]=(double)(i*j);
    }
}
/* A[i,k]=(i+k), B[k,j]=k*j -> C[i,j]=j*(i*S1+S2), valida sem outra multiplicacao O(N^3). */
static inline int validar(const double *c, int n) {
    const double s1=(double)n*(n-1)/2.0;
    const double s2=(double)(n-1)*n*(2.0*n-1.0)/6.0;
    int indices[]={0,n/4,n/2,n-1};
    for (int x=0;x<4;x++) for (int y=0;y<4;y++) {
        int i=indices[x],j=indices[y];
        double esperado=j*(i*s1+s2);
        double recebido=c[(size_t)i*n+j];
        double tolerancia=1e-9*(1.0+fabs(esperado));
        if(fabs(esperado-recebido)>tolerancia) {
            fprintf(stderr,"Erro C[%d,%d]: obtido %.10g esperado %.10g\n",i,j,recebido,esperado);
            return 0;
        }
    }
    return 1;
}
static inline void resumo(const char *nome, const double *c, int n, int p, int bloco, double tempo) {
    printf("Programa=%s N=%d Threads=%d Bloco=%d Tempo=%.9f s GFLOPS=%.5f Validacao=%s Ccentro=%.2f\n",
           nome, n, p, bloco, tempo, 2.0*(double)n*n*n/(1e9*tempo),
           validar(c,n)?"CORRETO":"ERRO", c[(size_t)(n/2)*n+(n/2)]);
}
#endif
