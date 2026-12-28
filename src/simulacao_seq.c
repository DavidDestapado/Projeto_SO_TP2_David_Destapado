#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXPAL 64
#define MAXENTRADAS 20000

struct Entrada {
    char abrev[MAXPAL];
    char palavra[MAXPAL];
};

struct Dicionario {
    char nome[32];
    struct Entrada *v;
    int n;
};

/* Lê um dicionário (duas colunas: abreviatura e palavra).
   Devolve 0 em caso de sucesso e -1 em caso de erro. */
int carregar_dicionario(char *ficheiro, struct Dicionario *d)
{
    FILE *f;
    char linha[200];

    f = fopen(ficheiro, "r");
    if (f == NULL) {
        perror(ficheiro);
        return -1;
    }

    d->v = malloc(MAXENTRADAS * sizeof(struct Entrada));
    if (d->v == NULL) {
        fclose(f);
        return -1;
    }
    d->n = 0;

    while (fgets(linha, sizeof(linha), f) != NULL && d->n < MAXENTRADAS) {
        if (sscanf(linha, "%63s %63s", d->v[d->n].abrev, d->v[d->n].palavra) == 2) {
            d->n++;
        }
    }

    fclose(f);
    return 0;
}

int main(int argc, char *argv[])
{
    struct Dicionario d;

    if (argc != 2) {
        fprintf(stderr, "Uso: %s dicionario\n", argv[0]);
        return 1;
    }
    if (carregar_dicionario(argv[1], &d) != 0) {
        return 1;
    }
    printf("Entradas lidas: %d\n", d.n);
    free(d.v);
    return 0;
}
