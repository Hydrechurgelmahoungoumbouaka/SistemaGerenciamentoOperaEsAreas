#include "listaVoo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAP_INICIAL 10

struct ListaVoo
{
    tVoo **vet;
    int qtd;
    int cap;
};

ListaVoo *criaListaVoo()
{
    ListaVoo *l = malloc(sizeof(ListaVoo));
    if (!l)
        return NULL;

    l->cap = CAP_INICIAL;
    l->qtd = 0;
    l->vet = malloc(l->cap * sizeof(tVoo *));
    return l;
}

void liberaListaVoo(ListaVoo *l)
{
    if (!l)
        return;

    for (int i = 0; i < l->qtd; i++)
        liberaVoo(l->vet[i]);

    free(l->vet);
    free(l);
}

tVoo *buscaVoo(ListaVoo *l, char *codigo)
{
    for (int i = 0; i < l->qtd; i++)
    {
        if (strcmp(getCodigoVoo(l->vet[i]), codigo) == 0)
            return l->vet[i];
    }
    return NULL;
}

int aeronaveDisponivel(ListaVoo *l, tAeronave *a, tData *data, int horaSaida, int horaChegada)
{
    for (int i = 0; i < l->qtd; i++)
    {
        tVoo *v = l->vet[i];

        if (getAeronaveVoo(v) == a &&
            comparaData(getDataVoo(v), data))
        {

            if (horaSaida < getHoraChegadaVoo(v) &&
                getHoraSaidaVoo(v) < horaChegada)
                return 0;
        }
    }
    return 1;
}

int insereVoo(ListaVoo *l, tVoo *v)
{
    if (!l || !v)
        return 0;

    if (buscaVoo(l, getCodigoVoo(v)) != NULL)
    {
        liberaVoo(v);
        return 0;
    }

    if (getAeronaveVoo(v) == NULL)
    {
        liberaVoo(v);
        return 0;
    }

    if (l->qtd == l->cap)
    {
        l->cap *= 2;
        l->vet = (tVoo **)realloc(l->vet, l->cap * sizeof(tVoo *));
        if (l->vet == NULL)
        {
            printf("Erro ao realocar memoria de voo.\n");
            exit(1);
        }
    }

    l->vet[l->qtd++] = v;
    return 1;
}

int getQtdVoos(ListaVoo *l)
{
    int contador = 0;
    for (int i = 0; i < l->qtd; i++)
    {
        contador++;
    }
    return contador;
}

tVoo *buscaVooCodigo(ListaVoo *lv, const char *codigo)
{
    for (int i = 0; i < lv->qtd; i++)
    {
        if (strcmp(getCodigoVoo(lv->vet[i]), codigo) == 0)
            return lv->vet[i];
    }
    return NULL;
}