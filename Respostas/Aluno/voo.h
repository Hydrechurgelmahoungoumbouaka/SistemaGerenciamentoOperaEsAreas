#ifndef _VOO_H
#define _VOO_H

#define TAM_CODIGO 21
#define TAM_CIDADE 51

#include "data.h"
#include "aeronave.h"
#include "listaAeronave.h"

typedef struct Voo tVoo;

/* Cria um voo */
tVoo *criaVoo(char *codigo, char *origem, char *destino, tAeronave *aeronave, tData *data, int horaSaida, int horaChegada, float preco);

/* Lê um voo da entrada padrão */
tVoo *leVoo(ListaAeronave *la);

/* Imprime os dados do voo */
void imprimeVoo(tVoo *v);

/* Getters */
char *getCodigoVoo(tVoo *v);
char *getOrigemVoo(tVoo *v);
char *getDestinoVoo(tVoo *v);
tAeronave *getAeronaveVoo(tVoo *v);
tData *getDataVoo(tVoo *v);
int getHoraSaidaVoo(tVoo *v);
int getHoraChegadaVoo(tVoo *v);
float getPrecoVoo(tVoo *v);

/* Verifica se há conflito de horário com outro voo */
int conflitoHorarioVoo(tVoo *v, tVoo *outro);

/* Libera memória */
void liberaVoo(tVoo *v);

#endif
