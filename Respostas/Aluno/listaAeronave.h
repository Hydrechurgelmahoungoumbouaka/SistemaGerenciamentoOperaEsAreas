#ifndef _LISTA_AERONAVE_H
#define _LISTA_AERONAVE_H

#include "aeronave.h"

typedef struct ListaAeronave ListaAeronave;

/* Cria e libera lista */
ListaAeronave *criaListaAeronave();
void liberaListaAeronave(ListaAeronave *l);

/* Insere aeronave se código ainda não existir
 * Retorna 1 se inseriu, 0 caso contrário */
int insereAeronave(ListaAeronave *l, tAeronave *a);

/* Busca aeronave pelo código */
tAeronave *buscaAeronave(ListaAeronave *l, char *codigo);

/* Imprime todas as aeronaves */
void imprimeListaAeronave(ListaAeronave *l);

/* Retorna quantidade de aeronaves */
int getQtdAeronaves(ListaAeronave *l);

#endif
