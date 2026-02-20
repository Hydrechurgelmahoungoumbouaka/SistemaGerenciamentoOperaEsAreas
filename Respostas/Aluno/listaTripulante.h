#ifndef _LISTATRIPULANTES_H
#define _LISTATRIPULANTES_H

#include "tripulante.h"
#include "data.h"

/* Tipo opaco da lista de tripulantes */
typedef struct ListaTripulantes tListaTripulantes;

/**
 * @brief Cria uma lista vazia de tripulantes
 * @return Ponteiro para a lista criada
 */
tListaTripulantes *criaListaTripulantes();

/**
 * @brief Insere um tripulante na lista
 * @param lt Ponteiro para a lista de tripulantes
 * @param t Ponteiro para o tripulante
 */
void insereTripulanteLista(tListaTripulantes *lt, tTripulante *t);

/**
 * @brief Compara um CPF com os CPFs armazenados na lista
 * @param lt Ponteiro para a lista
 * @param cpf CPF a ser buscado
 * @return Índice do tripulante encontrado ou -1 se não existir
 */
int comparaCPFTripulantes(tListaTripulantes *lt, char *cpf);

/**
 * @brief Desaloca toda a memória associada à lista de tripulantes
 * @param lt Ponteiro para a lista
 */
void desalocaListaTripulantes(tListaTripulantes *lt);

/**
 * @brief Retorna a quantidade de tripulantes cadastrados
 * @param lt Ponteiro para a lista
 * @return Quantidade de tripulantes
 */
int getQtdTripulantesCadastrados(tListaTripulantes *lt);

/**
 * @brief Retorna o tripulante armazenado em uma posição da lista
 * @param lt Ponteiro para a lista
 * @param i Índice desejado
 * @return Ponteiro para o tripulante
 */
tTripulante *getTripulanteNaLista(tListaTripulantes *lt, int i);

/**
 * @brief Contabiliza horas trabalhadas de um tripulante a partir do CPF
 * @param lt Ponteiro para a lista
 * @param cpf CPF do tripulante
 * @param horas Quantidade de horas a adicionar
 */
void contabilizaHorasTripulantes(tListaTripulantes *lt, char *cpf, int horas);

/**
 * @brief Troca a posição de dois tripulantes adjacentes na lista
 * @param lt Ponteiro para a lista
 * @param i Índice inicial da troca
 */
void trocaTripulantes(tListaTripulantes *lt, int i);

/**
 * @brief Cria uma cópia da lista de tripulantes
 * @param lt Ponteiro para a lista original
 * @return Nova lista copiada
 */
tListaTripulantes *copiaListaTripulantes(tListaTripulantes *lt);

/**
 * @brief Gera um ranking dos tripulantes
 * @param lt Ponteiro para a lista
 */
void rankingTripulantes(tListaTripulantes *lt);

/**
 * @brief Notifica/imprime todos os tripulantes da lista
 * @param lt Ponteiro para a lista
 */
void notificaListaTripulantes(tListaTripulantes *lt);

/**
 * @brief Notifica/imprime o ranking dos tripulantes
 * @param lt Ponteiro para a lista
 */
void notificaRankingTripulantes(tListaTripulantes *lt);

/**
 * @brief Calcula a média do tempo trabalhado dos tripulantes
 * @param lt Ponteiro para a lista
 * @return Média do tempo trabalhado
 */
int trocaPosicaoTripulantesNaLista(tListaTripulantes *lt,int i);
int mediaHorasTripulantes(tListaTripulantes *lt);

#endif
