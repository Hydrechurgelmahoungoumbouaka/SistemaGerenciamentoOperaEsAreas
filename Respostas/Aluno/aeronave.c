#include "aeronave.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Aeronave
{
    char codigo[TAM_CODIGO];
    char modelo[TAM_MODELO];
    int capacidade;
    int deslocada; /* 0 = disponvel e 1 = em uso */
};

tAeronave *criaAeronave(char *codigo, char *modelo, int capacidade)
{
    tAeronave *a = malloc(sizeof(tAeronave));
    if (!a)
        return NULL;

    strcpy(a->codigo, codigo);
    strcpy(a->modelo, modelo);
    a->capacidade = capacidade;
    a->deslocada = 0;

    return a;
}

tAeronave *leAeronave()
{
    char codigo[TAM_CODIGO];
    char modelo[TAM_MODELO];
    int capacidade;

    scanf("%[^\n]\n", codigo);
    scanf("%[^\n]\n", modelo);
    scanf("%d\n", &capacidade);

    return criaAeronave(codigo, modelo, capacidade);
}

void imprimeAeronave(tAeronave *a)
{
    if (a == NULL)
    {
        printf("Nenhuma areronave foi cadastrada no sistema.\n");
        exit(1);
    }
    if (a != NULL)
    {
        printf("- Aeronave: %s\n", a->codigo);
        printf("- Modelo: %s\n", a->modelo);
        printf("- Capacidade: %d\n", a->capacidade);
    }
    else
    {
        exit(1);
    }
}

void deslocaAeronave(tAeronave *a)
{
    a->deslocada = 1;
}

char *getCodigoAeronave(tAeronave *a)
{
    return a ? a->codigo : NULL;
}

char *getModeloAeronave(tAeronave *a)
{
    return a ? a->modelo : NULL;
}

int getCapacidadeAeronave(tAeronave *a)
{
    return a ? a->capacidade : 0;
}

void liberaAeronave(tAeronave *a)
{
    free(a);
}
