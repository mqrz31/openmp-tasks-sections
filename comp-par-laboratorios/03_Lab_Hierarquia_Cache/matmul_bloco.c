#include "matrizes.h"
int main(int argc,char **argv) {
    int n=parse_dim(argc>1?argv[1]:"512");
    int block=argc>2?atoi(argv[2]):64;
    if(block<1||block>n){fprintf(stderr,"Tamanho de bloco invalido\n");return 1;}
    double *a=alocar(n,0),*b=alocar(n,0),*c=alocar(n,1);
    inicializar(a,b,n);
    double t=instante();
    for(int ii=0;ii<n;ii+=block)for(int jj=0;jj<n;jj+=block)for(int kk=0;kk<n;kk+=block) {
        int imax=ii+block<n?ii+block:n;
        int jmax=jj+block<n?jj+block:n;
        int kmax=kk+block<n?kk+block:n;
        for(int i=ii;i<imax;i++)for(int k=kk;k<kmax;k++) {
            double r=a[(size_t)i*n+k];
            for(int j=jj;j<jmax;j++)c[(size_t)i*n+j]+=r*b[(size_t)k*n+j];
        }
    }
    double tempo=instante()-t;
    resumo("matmul_bloco",c,n,1,block,tempo);
    int ok=validar(c,n);free(a);free(b);free(c);return ok?0:1;
}
