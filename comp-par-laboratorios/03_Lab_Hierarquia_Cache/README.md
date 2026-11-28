# Lab Hierarquia / Cache / Pthreads

Compilar: `make`. O Makefile produz variantes `*_O0`, `*_O3`, `matmul_pthreads_O3` e `matmul_pthreads_bloco_O3`.

Uso:

- `./varredura_linha_O3 8192`
- `./varredura_coluna_O3 8192`
- `./matmul_padrao_O3 1024`
- `./matmul_bloco_O3 1024 64`
- `./matmul_pthreads_O3 512 4`
- `./matmul_pthreads_bloco_O3 512 4 64`

Inicialização conforme o PDF: `A[i*N+j]=(double)(i+j)` e `B[i*N+j]=(double)(i*j)`.

Validação por expressão fechada do produto para posições amostradas. Tempos obtidos com `clock_gettime(CLOCK_MONOTONIC)`.

**Pendente:** Cachegrind/Perf não acessível neste ambiente; execute conforme `TESTES_E_LIMITACOES.md`. Uma combinação grande (`matmul_padrao_O0 1536`) excedeu o tempo de execução do ensaio.
