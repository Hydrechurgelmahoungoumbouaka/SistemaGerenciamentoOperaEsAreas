#include "listaAeronave.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAP_INICIAL 10

struct ListaAeronave
{
    tAeronave **vet;
    int qtd;
    int cap;
};

ListaAeronave *criaListaAeronave()
{
    ListaAeronave *l = malloc(sizeof(ListaAeronave));
    if (!l)
        return NULL;

    l->cap = CAP_INICIAL;
    l->qtd = 0;
    l->vet = malloc(l->cap * sizeof(tAeronave *));
    return l;
}

void liberaListaAeronave(ListaAeronave *l)
{
    if (!l)
        return;

    for (int i = 0; i < l->qtd; i++)
        liberaAeronave(l->vet[i]);

    free(l->vet);
    free(l);
}

tAeronave *buscaAeronave(ListaAeronave *l, char *codigo)
{
    for (int i = 0; i < l->qtd; i++)
    {
        if (strcmp(getCodigoAeronave(l->vet[i]), codigo) == 0)
            return l->vet[i];
    }
    return NULL;
}

int insereAeronave(ListaAeronave *l, tAeronave *a)
{
    if (!l || !a)
        return 0;

    if (buscaAeronave(l, getCodigoAeronave(a)) != NULL)
    {
        deslocaAeronave(a);
        return 0;
    }

    if (l->qtd == l->cap)
    {
        l->cap *= 2;
        l->vet = realloc(l->vet, l->cap * sizeof(tAeronave *));
    }

    l->vet[l->qtd++] = a;
    return 1;
}

void imprimeListaAeronave(ListaAeronave *l)
{
    for (int i = 0; i < l->qtd; i++)
    {
        imprimeAeronave(l->vet[i]);
        printf("\n");
    }
}

int getQtdAeronaves(ListaAeronave *l)
{
    int cont = 0;
    for (int i = 0; i < l->qtd; i++)
    {
        cont++;
    }
    return cont;
}
