#include <stdio.h>
#include "comum.h"

int main(int argc, char *argv[])
{
    struct Resultado r;
    FILE *f;
    int i;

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

    /* Os conjuntos vêm em pares (nome, ficheiro) a partir de argv[3] */
    for (i = 3; i < 9; i = i + 2) {
        if (simular_conjunto(argv[1], argv[i + 1], &r) != 0) {
            return 1;
        }
        if (escrever_registo(argv[2], argv[i], &r) != 0) {
            return 1;
        }
    }
    return 0;
}
