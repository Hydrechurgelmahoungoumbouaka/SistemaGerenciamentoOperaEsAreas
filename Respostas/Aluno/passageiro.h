#ifndef _PASSAGEIRO_H
#define _PASSAGEIRO_H

#include "data.h"

/* Tamanhos máximos das strings */
#define TAM_GENERO 20
#define TAM_FIDELIDADE 20
#define TAM_NOME 100
#define TAM_CPF 16
#define TAM_TELEFONE 16

/* Tipo abstrato Passageiro */
typedef struct Passageiro tPassageiro;

/**
 * @brief Cria um passageiro com todas as informações básicas
 * @param nome Nome completo do passageiro
 * @param cpf CPF do passageiro
 * @param data Data de nascimento
 * @param telefone Telefone para contato
 * @param genero Gênero do passageiro (string)
 * @param fidelidade Programa de fidelidade (string)
 * @return Ponteiro para o passageiro criado
 */
tPassageiro *criaPassageiro(char *nome, char *cpf, tData *data, char *telefone, char *genero, char *fidelidade);

/**
 * @brief Lê os dados de um passageiro da entrada padrão
 * @return Ponteiro para o passageiro lido
 */
tPassageiro *lePassageiro();

/**
 * @brief Imprime todas as informações de um passageiro
 * @param p Ponteiro para o passageiro
 */
void imprimePassageiro(tPassageiro *p);

/**
 * @brief Libera a memória ocupada por um passageiro
 * @param p Ponteiro para o passageiro
 */
void deslocaPassageiro(tPassageiro *p);

/**
 * @brief Retorna o CPF do passageiro
 * @param p Ponteiro para o passageiro
 * @return String com o CPF
 */
char *getCpfPassageiro(tPassageiro *p);

/**
 * @brief Retorna o nome do passageiro
 * @param p Ponteiro para o passageiro
 * @return String com o nome
 */
char *getNomePassageiro(tPassageiro *p);

/**
 * @brief Retorna o telefone do passageiro
 * @param p Ponteiro para o passageiro
 * @return String com o telefone
 */
char *getTelefonePassageiro(tPassageiro *p);

/**
 * @brief Retorna o gênero do passageiro
 * @param p Ponteiro para o passageiro
 * @return String com o gênero
 */
char *getGeneroPassageiro(tPassageiro *p);
char *getFidelidadePassageiro(tPassageiro *p);

/**
 * @brief Retorna a data de nascimento do passageiro
 * @param p Ponteiro para o passageiro
 * @return Ponteiro para a data de nascimento
 */
tData *getNascimentoPassageiro(tPassageiro *p);

int getReservasSolicitados(tPassageiro *p);
void AtualizaQtdReserva(tPassageiro *antigo, tPassageiro *novo);

void AcrescentaReservaPassageiro(tPassageiro *p);
/**
 * @brief Calcula o preço da passagem com desconto baseado no programa de fidelidade
 * @param p Ponteiro para o passageiro
 * @param valorOriginal Valor original da passagem
 * @return Valor final com desconto aplicado
 */
float calculaDescontoPassagem(tPassageiro *p, float valorOriginal);
#endif
