#include "matrizes.h"
#include <pthread.h>
typedef struct {const double *a,*b;double *c;int n,inicio,fim;} Args;
static void *worker(void *param){
    Args *p=param;int n=p->n;
    for(int i=p->inicio;i<p->fim;i++)for(int j=0;j<n;j++) {
        double s=0;
        for(int k=0;k<n;k++)s+=p->a[(size_t)i*n+k]*p->b[(size_t)k*n+j];
        p->c[(size_t)i*n+j]=s;
    }
    return NULL;
}
int main(int argc,char **argv){
    int n=parse_dim(argc>1?argv[1]:"512"),p=argc>2?atoi(argv[2]):4;
    if(p<1||p>128||p>n){fprintf(stderr,"Threads invalidas\n");return 1;}
    double *a=alocar(n,0),*b=alocar(n,0),*c=alocar(n,1);inicializar(a,b,n);
    pthread_t *t=calloc((size_t)p,sizeof *t);Args *args=calloc((size_t)p,sizeof *args);
    if(!t||!args){perror("calloc");return 1;}
    double inicio=instante();
    for(int i=0;i<p;i++) {
        args[i]=(Args){a,b,c,n,(int)(((long long)n*i)/p),(int)(((long long)n*(i+1))/p)};
        if(pthread_create(&t[i],NULL,worker,&args[i])){perror("pthread_create");return 1;}
    }
    for(int i=0;i<p;i++)pthread_join(t[i],NULL);
    double tempo=instante()-inicio;
    resumo("matmul_pthreads",c,n,p,0,tempo);
    int ok=validar(c,n);free(a);free(b);free(c);free(t);free(args);return ok?0:1;
}
