# Computação Paralela - Exercícios e Laboratórios

**Aluno:** Matheus Queiroz — **RA:** 10386459

## Atividades

- `01_Pipes_e_Memoria`: comunicação pai-filho com três pipes; palíndromo e inversão por memória compartilhada.
- `02_Lab_Pthreads`: conta corrente (sequencial, corrida, mutex); números primos, Monte Carlo π, soma de vetores; comparação Python/GIL.
- `03_Lab_Hierarquia_Cache`: varredura linha/coluna, multiplicação padrão, blocagem e Pthreads.

## Compilação

```bash
make -C 01_Pipes_e_Memoria
make -C 02_Lab_Pthreads
make -C 03_Lab_Hierarquia_Cache
```

## Testes automatizados

O GitHub Actions executa todos os exercícios e salva os resultados em `logs_github`, `prints_github` e `dados_github.csv` como artefato da execução.

Os executáveis recebem os argumentos descritos nos respectivos README de cada atividade.
