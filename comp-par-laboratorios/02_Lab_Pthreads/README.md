# Lab Pthreads

Compilar: `make` (gcc -O2 -Wall -Wextra -pthread).

Executáveis: `contacorrente_seq`, `contacorrente_f1`, `contacorrente_f2` (50 milhões de depósitos e saques em cada função); `primos <K> <threads>`; `monte_carlo_pi <N> <threads>`; `soma_vetores <N> <threads>`.

Python: `python3 seq.py [N]` e `python3 threads.py [N]`, N padrão = 100 milhões.

**Aviso:** `contacorrente_f1.c` contém uma condição de corrida intencional e não deve ser usado para operações bancárias reais.

Consultar o relatório PDF, os CSV e os logs no ZIP. As métricas foram medidas no ambiente do assistente; variam conforme o hardware.
