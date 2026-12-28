#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXPAL 64
#define MAXENTRADAS 20000
#define MAXLINHA 1000
/* Segundos bytes das letras acentuadas (a seguir ao byte 0xC3): á à â ã é ê í ó ô õ ú ç ü */
#define ACENTOS "\xA1\xA0\xA2\xA3\xA9\xAA\xAD\xB3\xB4\xB5\xBA\xA7\xBC"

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

/* Compara duas entradas pela palavra (usada por qsort e bsearch) */
int comparar(const void *a, const void *b)
{
    const struct Entrada *ea = a;
    const struct Entrada *eb = b;
    return strcmp(ea->palavra, eb->palavra);
}

/* Número de caracteres (e não de bytes) de uma string UTF-8 */
int comprimento_utf8(char *s)
{
    int n = 0;
    int i;

    for (i = 0; s[i] != '\0'; i++) {
        if ((s[i] & 0xC0) != 0x80) {
            n++;
        }
    }
    return n;
}

/* Conta a palavra e, se existir no dicionário, usa a abreviatura */
void tratar_palavra(char *palavra, struct Dicionario *d, struct Resultado *r)
{
    struct Entrada chave;
    struct Entrada *achada;
    int tam;

    tam = comprimento_utf8(palavra);
    r->original += tam;

    strcpy(chave.palavra, palavra);
    achada = bsearch(&chave, d->v, d->n, sizeof(struct Entrada), comparar);

    if (achada != NULL) {
        r->substituidas++;
        r->abreviado += comprimento_utf8(achada->abrev);
    } else {
        r->abreviado += tam;
    }
}

/* Lê o texto e calcula as métricas para um dicionário */
int simular(char *texto, struct Dicionario *d, struct Resultado *r)
{
    FILE *f;
    char linha[MAXLINHA];
    char palavra[MAXPAL];
    int np, i, tam;
    unsigned char c, c2;

    f = fopen(texto, "r");
    if (f == NULL) {
        perror(texto);
        return -1;
    }

    r->substituidas = 0;
    r->original = 0;
    r->abreviado = 0;

    while (fgets(linha, sizeof(linha), f) != NULL) {
        np = 0;
        i = 0;
        while (linha[i] != '\0') {
            tam = 0;      /* bytes da letra que começa em linha[i]; 0 se não for letra */
            c2 = 0;
            c = linha[i];
            if (c >= 'A' && c <= 'Z') {
                c = c + 32;
            }
            if (c >= 'a' && c <= 'z') {
                tam = 1;
            } else if (c == 0xC3 && linha[i + 1] != '\0') {
                c2 = linha[i + 1];
                if (c2 >= 0x80 && c2 <= 0x9E && c2 != 0x97) {
                    c2 = c2 + 0x20;       /* maiúscula acentuada -> minúscula */
                }
                if (strchr(ACENTOS, c2) != NULL) {
                    tam = 2;
                }
            }

            if (tam > 0) {
                if (np + 2 < MAXPAL) {
                    palavra[np++] = c;
                    if (tam == 2) {
                        palavra[np++] = c2;
                    }
                }
                i = i + tam;
            } else {
                if (np > 0) {
                    palavra[np] = '\0';
                    tratar_palavra(palavra, d, r);
                    np = 0;
                }
                i++;
            }
        }
        if (np > 0) {
            palavra[np] = '\0';
            tratar_palavra(palavra, d, r);
        }
    }

    fclose(f);
    return 0;
}

int main(int argc, char *argv[])
{
    struct Dicionario d;
    struct Resultado r;
    double poupanca = 0;

    if (argc != 3) {
        fprintf(stderr, "Uso: %s texto dicionario\n", argv[0]);
        return 1;
    }
    if (carregar_dicionario(argv[2], &d) != 0) {
        return 1;
    }
    qsort(d.v, d.n, sizeof(struct Entrada), comparar);

    if (simular(argv[1], &d, &r) != 0) {
        free(d.v);
        return 1;
    }
    if (r.original > 0) {
        poupanca = (double)(r.original - r.abreviado) / r.original * 100;
    }

    printf("Palavras substituidas: %ld\n", r.substituidas);
    printf("Caracteres originais: %ld\n", r.original);
    printf("Caracteres apos substituicao: %ld\n", r.abreviado);
    printf("Poupanca: %.2f%%\n", poupanca);

    free(d.v);
    return 0;
}
