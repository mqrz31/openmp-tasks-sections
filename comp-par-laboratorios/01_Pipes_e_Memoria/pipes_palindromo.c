#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

#define TAM 256

typedef struct { char texto[TAM]; } Mensagem;
static void falha(const char *s) { perror(s); exit(EXIT_FAILURE); }
static void escrever_tudo(int fd, const void *buf, size_t n) {
    const char *p = buf;
    while (n) { ssize_t r = write(fd, p, n); if (r < 0 && errno == EINTR) continue;
        if (r <= 0) falha("write");
        p += r;
        n -= (size_t)r;
    }
}
static void ler_tudo(int fd, void *buf, size_t n) {
    char *p = buf;
    while (n) { ssize_t r = read(fd, p, n); if (r < 0 && errno == EINTR) continue;
        if (r <= 0) { fprintf(stderr, "Falha ao ler do pipe\n"); exit(EXIT_FAILURE); }
        p += r; n -= (size_t)r; }
}
int main(void) {
    Mensagem original = {{0}}, invertida = {{0}};
    int palindromo = 0;
    printf("Digite uma palavra: "); fflush(stdout);
    if (!fgets(original.texto, TAM, stdin)) return 1;
    original.texto[strcspn(original.texto, "\n")] = '\0';
    if (!original.texto[0] || strchr(original.texto, ' ')) {
        fprintf(stderr, "Digite uma palavra nao vazia e sem espacos.\n"); return 1;
    }
    int pipe1[2], pipe2[2], pipe3[2];
    if (pipe(pipe1) || pipe(pipe2) || pipe(pipe3)) falha("pipe");
    pid_t pid = fork();
    if (pid < 0) falha("fork");
    if (pid == 0) {
        close(pipe1[1]); close(pipe2[0]); close(pipe3[0]);
        Mensagem recebida = {{0}}, resposta = {{0}};
        ler_tudo(pipe1[0], &recebida, sizeof recebida);
        size_t n = strlen(recebida.texto);
        for (size_t i = 0; i < n; i++) resposta.texto[i] = recebida.texto[n - 1 - i];
        int eh_palindromo = strcmp(recebida.texto, resposta.texto) == 0;
        escrever_tudo(pipe2[1], &resposta, sizeof resposta);
        escrever_tudo(pipe3[1], &eh_palindromo, sizeof eh_palindromo);
        close(pipe1[0]); close(pipe2[1]); close(pipe3[1]);
        _exit(EXIT_SUCCESS);
    }
    close(pipe1[0]); close(pipe2[1]); close(pipe3[1]);
    escrever_tudo(pipe1[1], &original, sizeof original);
    close(pipe1[1]);
    ler_tudo(pipe2[0], &invertida, sizeof invertida);
    ler_tudo(pipe3[0], &palindromo, sizeof palindromo);
    close(pipe2[0]); close(pipe3[0]);
    int status;
    if (waitpid(pid, &status, 0) < 0) falha("waitpid");
    if (!WIFEXITED(status) || WEXITSTATUS(status) != 0) return 1;
    printf("Palavra invertida: %s\n", invertida.texto);
    printf("E palindromo? %s\n", palindromo ? "Sim" : "Nao");
    return 0;
}
