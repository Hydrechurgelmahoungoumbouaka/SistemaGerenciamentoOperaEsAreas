#ifndef _GERENCIA_H_
#define _GERENCIA_H_

#include "listaPassageiro.h"
#include "listaTripulante.h"
#include "listaAeronave.h"
#include "listaVoo.h"
#include "fila.h"
#include "economica.h"
#include "executiva.h"
#include "prime.h"

#define MAX_TAM_TIPO 20
#define MAX_TAM_ACAO 35

/* Define a estrutura tGerencia de forma opaca */
typedef struct Gerencia tGerencia;

/* Cria e inicializa a gerência do sistema */
tGerencia *criaGerencia();

/* Libera toda a memória da gerência */
void liberaGerencia(tGerencia *g);

/* Lê uma reserva da entrada padrão e cadastra na fila */
void leCadastraReserva(Fila *f);

/* Realiza ação solicitada pelo usuário */
void realizaAcao(Fila *f, tListaPassageiro *lp, tListaTripulantes *lt, ListaAeronave *la, ListaVoo *lv);

/* Distribui reservas da fila entre os tripulantes e processa reservas */
void distribuiReservaFila(Fila *f, tListaTripulantes *lt, tListaPassageiro *lp, ListaVoo *lv);

/* Gera relatório do sistema */
void geraRelatorio(Fila *f, tListaTripulantes *lt, tListaPassageiro *lp, ListaAeronave *la, ListaVoo *lv);
float calculaPrecoEconomica(void *dado, float precoVoo);
#endif // _GERENCIA_H_
