#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/wait.h>
#define TAM 256
typedef struct { char palavra[TAM]; int palindromo; } Dados;
int main(void) {
    Dados *area = mmap(NULL, sizeof(*area), PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (area == MAP_FAILED) { perror("mmap"); return 1; }
    printf("Digite uma palavra: "); fflush(stdout);
    if (!fgets(area->palavra, TAM, stdin)) { munmap(area, sizeof(*area)); return 1; }
    area->palavra[strcspn(area->palavra, "\n")] = '\0';
    if (!area->palavra[0] || strchr(area->palavra, ' ')) {
        fprintf(stderr, "Digite uma palavra nao vazia e sem espacos.\n");
        munmap(area, sizeof(*area)); return 1;
    }
    pid_t pid = fork();
    if (pid == -1) { perror("fork"); munmap(area, sizeof(*area)); return 1; }
    if (pid == 0) {
        size_t n = strlen(area->palavra);
        area->palindromo = 1;
        for (size_t i = 0; i < n / 2; i++) {
            if (area->palavra[i] != area->palavra[n - 1 - i]) {
                area->palindromo = 0; break;
            }
        }
        munmap(area, sizeof(*area)); _exit(0);
    }
    int status;
    if (waitpid(pid, &status, 0) < 0) { perror("waitpid"); munmap(area, sizeof(*area)); return 1; }
    if (!WIFEXITED(status) || WEXITSTATUS(status)) { munmap(area, sizeof(*area)); return 1; }
    printf("A palavra '%s' %s palindromo.\n", area->palavra, area->palindromo ? "e" : "nao e");
    munmap(area, sizeof(*area));
    return 0;
}
