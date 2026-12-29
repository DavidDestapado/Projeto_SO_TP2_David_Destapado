#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "comum.h"

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

struct Tarefa {
    char *texto;
    char *saida;
    char *nome;
    char *dicionario;
    int erro;
};

/* Função executada por cada thread: simula o seu conjunto e escreve o resultado */
void *executar(void *arg)
{
    struct Tarefa *t = arg;
    struct Resultado r;

    if (simular_conjunto(t->texto, t->dicionario, &r) != 0) {
        t->erro = 1;
        return NULL;
    }

    pthread_mutex_lock(&mutex);
    if (escrever_registo(t->saida, t->nome, &r) != 0) {
        t->erro = 1;
    }
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(int argc, char *argv[])
{
    pthread_t tid[3];
    struct Tarefa tarefas[3];
    FILE *f;
    int k, criadas = 0, erro = 0;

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

    /* Criar as três threads */
    for (k = 0; k < 3; k++) {
        tarefas[k].texto = argv[1];
        tarefas[k].saida = argv[2];
        tarefas[k].nome = argv[3 + 2 * k];
        tarefas[k].dicionario = argv[4 + 2 * k];
        tarefas[k].erro = 0;
        if (pthread_create(&tid[k], NULL, executar, &tarefas[k]) != 0) {
            fprintf(stderr, "Erro ao criar a thread %d\n", k + 1);
            erro = 1;
            break;
        }
        criadas++;
    }

    /* A thread principal espera pelas que foram criadas */
    for (k = 0; k < criadas; k++) {
        pthread_join(tid[k], NULL);
        if (tarefas[k].erro) {
            erro = 1;
        }
    }

    pthread_mutex_destroy(&mutex);

    if (erro) {
        fprintf(stderr, "Principal: houve erros nas simulacoes\n");
        return 1;
    }
    printf("Principal: as tres simulacoes terminaram\n");
    return 0;
}
