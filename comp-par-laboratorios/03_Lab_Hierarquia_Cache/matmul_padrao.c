#include "matrizes.h"
int main(int argc,char **argv) {
    int n=parse_dim(argc>1?argv[1]:"512");
    double *a=alocar(n,0),*b=alocar(n,0),*c=alocar(n,1);
    inicializar(a,b,n);
    double t=instante();
    for(int i=0;i<n;i++) for(int j=0;j<n;j++) {
        double s=0.0;
        for(int k=0;k<n;k++)s+=a[(size_t)i*n+k]*b[(size_t)k*n+j];
        c[(size_t)i*n+j]=s;
    }
    double tempo=instante()-t;
    resumo("matmul_padrao",c,n,1,0,tempo);
    int ok=validar(c,n);free(a);free(b);free(c);return ok?0:1;
}
