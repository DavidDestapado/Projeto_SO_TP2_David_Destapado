#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <pthread.h>
#include "comum.h"

int main(int argc, char *argv[])
{
    struct Resultado r;
    pthread_mutex_t *m;
    pthread_mutexattr_t atr;
    pid_t pid;
    FILE *f;
    int i, criados = 0, estado, erro = 0;

    if (argc != 9) {
        fprintf(stderr, "Uso: %s texto saida nome1 dic1 nome2 dic2 nome3 dic3\n", argv[0]);
        return 1;
    }

    /* Criar (ou esvaziar) o ficheiro de saída */
    f = fopen(argv[2], "w");
    if (f == NULL) {
        perror(argv[2]);
        return 1;
    }
    fclose(f);

    /* Mutex em memória partilhada, para os três processos o partilharem */
    m = mmap(NULL, sizeof(pthread_mutex_t), PROT_READ | PROT_WRITE,
             MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (m == MAP_FAILED) {
        perror("mmap");
        return 1;
    }
    pthread_mutexattr_init(&atr);
    pthread_mutexattr_setpshared(&atr, PTHREAD_PROCESS_SHARED);
    pthread_mutex_init(m, &atr);

    for (i = 3; i < 9; i = i + 2) {
        pid = fork();
        if (pid < 0) {
            perror("fork");
            erro = 1;
            break;
        }
        if (pid == 0) {
            /* Processo filho: simula o seu conjunto e escreve o resultado */
            if (simular_conjunto(argv[1], argv[i + 1], &r) != 0) {
                exit(1);
            }
            pthread_mutex_lock(m);
            if (escrever_registo(argv[2], argv[i], &r) != 0) {
                pthread_mutex_unlock(m);
                exit(1);
            }
            pthread_mutex_unlock(m);
            exit(0);
        }
        criados++;
    }

    /* Processo pai: espera por todos os filhos criados */
    for (i = 0; i < criados; i++) {
        if (wait(&estado) < 0) {
            perror("wait");
            erro = 1;
        } else if (!WIFEXITED(estado) || WEXITSTATUS(estado) != 0) {
            erro = 1;
        }
    }

    pthread_mutex_destroy(m);
    munmap(m, sizeof(pthread_mutex_t));

    if (erro) {
        fprintf(stderr, "Pai: houve erros nas simulacoes\n");
        return 1;
    }
    printf("Pai: as tres simulacoes terminaram\n");
    return 0;
}
