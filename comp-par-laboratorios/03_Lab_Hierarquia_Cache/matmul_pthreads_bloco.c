#include "matrizes.h"
#include <pthread.h>
typedef struct {const double *a,*b;double *c;int n,inicio,fim,bloco;} Args;
static void *worker(void *param){
    Args *p=param;int n=p->n,block=p->bloco;
    for(int ii=p->inicio;ii<p->fim;ii+=block)for(int jj=0;jj<n;jj+=block)for(int kk=0;kk<n;kk+=block){
        int imax=ii+block<p->fim?ii+block:p->fim;
        int jmax=jj+block<n?jj+block:n;
        int kmax=kk+block<n?kk+block:n;
        for(int i=ii;i<imax;i++)for(int k=kk;k<kmax;k++){
            double r=p->a[(size_t)i*n+k];
            for(int j=jj;j<jmax;j++)p->c[(size_t)i*n+j]+=r*p->b[(size_t)k*n+j];
        }
    }
    return NULL;
}
int main(int argc,char **argv){
    int n=parse_dim(argc>1?argv[1]:"512"),p=argc>2?atoi(argv[2]):4;
    int block=argc>3?atoi(argv[3]):64;
    if(p<1||p>128||p>n||block<1||block>n){fprintf(stderr,"Threads ou bloco invalidos\n");return 1;}
    double *a=alocar(n,0),*b=alocar(n,0),*c=alocar(n,1);inicializar(a,b,n);
    pthread_t *t=calloc((size_t)p,sizeof *t);Args *args=calloc((size_t)p,sizeof *args);
    if(!t||!args){perror("calloc");return 1;}
    double inicio=instante();
    for(int i=0;i<p;i++){
        args[i]=(Args){a,b,c,n,(int)(((long long)n*i)/p),(int)(((long long)n*(i+1))/p),block};
        if(pthread_create(&t[i],NULL,worker,&args[i])){perror("pthread_create");return 1;}
    }
    for(int i=0;i<p;i++)pthread_join(t[i],NULL);
    double tempo=instante()-inicio;
    resumo("matmul_pthreads_bloco",c,n,p,block,tempo);
    int ok=validar(c,n);free(a);free(b);free(c);free(t);free(args);return ok?0:1;
}
