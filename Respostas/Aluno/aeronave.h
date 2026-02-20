#ifndef _AERONAVE_H
#define _AERONAVE_H

typedef struct Aeronave tAeronave;

#define TAM_CODIGO 21
#define TAM_MODELO 51

tAeronave *criaAeronave(char *codigo, char *modelo, int capacidade);
tAeronave *leAeronave();
void imprimeAeronave(tAeronave *a);
void deslocaAeronave(tAeronave *a);
char *getCodigoAeronave(tAeronave *a);
char *getModeloAeronave(tAeronave *a);
int getCapacidadeAeronave(tAeronave *a);
void liberaAeronave(tAeronave *a);
#endif