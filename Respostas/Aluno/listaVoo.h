#ifndef _LISTA_VOO_H
#define _LISTA_VOO_H

#include "voo.h"
#include "listaAeronave.h"

typedef struct ListaVoo ListaVoo;

/* Cria e libera lista */
ListaVoo *criaListaVoo();
void liberaListaVoo(ListaVoo *l);

/* Insere voo se:
 * - código do voo não existir
 * - aeronave existir
 * - aeronave estiver disponível na data/horário
 * Retorna 1 se inseriu, 0 caso contrário */
int insereVoo(ListaVoo *l, tVoo *v);

/* Busca voo pelo código */
tVoo *buscaVoo(ListaVoo *l, char *codigo);

/* Verifica se aeronave está disponível */
int aeronaveDisponivel(ListaVoo *l, tAeronave *a, tData *data, int horaSaida, int horaChegada);

/* Retorna quantidade de voos */
int getQtdVoos(ListaVoo *l);
/* Busca voo pelo código */
tVoo *buscaVooCodigo(ListaVoo *lv, const char *codigo);

#endif
