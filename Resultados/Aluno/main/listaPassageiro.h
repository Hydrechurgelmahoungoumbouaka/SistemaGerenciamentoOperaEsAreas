#ifndef _LISTAPASSAGEIRO_H
#define _LISTAPASSAGEIRO_H

#include "passageiro.h"
#include "data.h"
#include "reserva.h"

/* Tipo abstrato da lista de passageiros */
typedef struct ListaPassageiro tListaPassageiro;

/**
 * @brief Cria uma lista vazia de passageiros
 * @return Ponteiro para a lista criada
 */
tListaPassageiro *criaListaPassageiro();

/**
 * @brief Insere um passageiro na lista
 * @param lp Ponteiro para a lista de passageiros
 * @param p Ponteiro para o passageiro a ser inserido
 */
void inserePassageiroLista(tListaPassageiro *lp, tPassageiro *p);

/**
 * @brief Libera toda a memória da lista de passageiros
 * @param lp Ponteiro para a lista
 */
void desalocaListaPassageiro(tListaPassageiro *lp);

/**
 * @brief Retorna a quantidade de passageiros cadastrados
 * @param lp Ponteiro para a lista
 * @return Quantidade de passageiros
 */
int getQtdPassageirosCadastrados(tListaPassageiro *lp);

/**
 * @brief Retorna o passageiro armazenado em uma posição da lista
 * @param lp Ponteiro para a lista
 * @param i Índice do passageiro
 * @return Ponteiro para o passageiro
 */
tPassageiro *getPassageiroNaLista(tListaPassageiro *lp, int i);

/**
 * @brief Compara CPFs na lista para verificar se já existe
 * @param lp Ponteiro para a lista
 * @param cpf CPF a ser comparado
 * @return 1 se existir, 0 caso contrário
 */
int comparaCPFPassageiro(tListaPassageiro *lp, char *cpf);

/**
 * @brief Troca a posição de dois passageiros na lista
 * @param lp Ponteiro para a lista
 * @param i Índice inicial da troca
 */
void trocaPosicaoPassageiros(tListaPassageiro *lp, int i);

/**
 * @brief Cria uma cópia da lista de passageiros
 * @param lp Ponteiro para a lista original
 * @return Nova lista copiada
 */
tListaPassageiro *copiaListaPassageiro(tListaPassageiro *lp);

/**
 * @brief Gera um ranking de passageiros
 * @param lp Ponteiro para a lista
 */
void rankingPassageiro(tListaPassageiro *lp);

/**
 * @brief Notifica todos os passageiros da lista
 * @param lp Ponteiro para a lista
 */
void notificaListaPassageiro(tListaPassageiro *lp);

/**
 * @brief Notifica os passageiros com base no ranking
 * @param lp Ponteiro para a lista
 */
void notificaRankingPassageiro(tListaPassageiro *lp);

/**
 * @brief Calcula a média de idade dos passageiros
 * @param lp Ponteiro para a lista
 * @return Média de idade
 */
int mediaIdadePassageiros(tListaPassageiro *lp);

/// @brief 
/// @param lp 
/// @param cpf 
/// @return 
tPassageiro *buscaPassageiroCPF(tListaPassageiro *lp, const char *cpf);

#endif
