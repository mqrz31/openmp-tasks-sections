# Exercícios das imagens: Pipes e memória compartilhada

Compilar: `make`  (Linux ou WSL com GCC).

- `pipes_palindromo.c`: um pai envia a palavra pelo pipe1, o filho retorna a invertida pelo pipe2 e o resultado de palíndromo pelo pipe3.
- `memoria_palindromo.c`: a palavra é compartilhada por mmap com MAP_SHARED após fork; o filho verifica palíndromo.
- `memoria_inverter.c`: idem para inversão.

Cada programa recebe a palavra pela entrada padrão. Exemplo: `printf 'arara\n' | ./pipes_palindromo`.
