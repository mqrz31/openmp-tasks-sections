#include "matrizes.h"
int main(int argc,char **argv) {
    int n=parse_dim(argc>1?argv[1]:"512");
    double *a=alocar(n,0);
    for(int i=0;i<n;i++)for(int j=0;j<n;j++)a[(size_t)i*n+j]=(double)(i+j);
    long long pares=0;
    double ini=instante();
    for(int j=0;j<n;j++)for(int i=0;i<n;i++)if((int)a[(size_t)i*n+j]%2==0)pares++;
    double tempo=instante()-ini;
    printf("Varredura=Coluna N=%d Pares=%lld Tempo=%.9f s\n",n,pares,tempo);
    free(a);return pares==((long long)n*n+(n%2))/2 ? 0 : 1;
}
