#ifndef COMUM_H
#define COMUM_H

#define MAXPAL 64
#define MAXENTRADAS 20000
#define MAXLINHA 1000

struct Entrada {
    char abrev[MAXPAL];
    char palavra[MAXPAL];
};

struct Dicionario {
    char nome[32];
    struct Entrada *v;
    int n;
};

struct Resultado {
    long substituidas;
    long original;
    long abreviado;
};

int carregar_dicionario(char *ficheiro, struct Dicionario *d);
int comparar(const void *a, const void *b);
int comprimento_utf8(char *s);
void tratar_palavra(char *palavra, struct Dicionario *d, struct Resultado *r);
int simular(char *texto, struct Dicionario *d, struct Resultado *r);
int simular_conjunto(char *texto, char *ficheiro_dic, struct Resultado *r);
int escrever_registo(char *saida, char *nome, struct Resultado *r);

#endif
