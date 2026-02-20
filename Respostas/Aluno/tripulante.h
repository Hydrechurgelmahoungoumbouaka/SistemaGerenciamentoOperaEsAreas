#ifndef _TRIPULANTE_H
#define _TRIPULANTE_H

#include "data.h"

/* Tamanhos máximos das strings */
#define TAM_GENERO 20
#define TAM_CARGO 20
#define TAM_NOME 100
#define TAM_CPF 16
#define TAM_TELEFONE 16

/* Tipo abstrato Tripulante */
typedef struct Tripulante tTripulante;

/**
 * @brief Cria um tripulante com todas as suas informações
 * @param nome Nome completo do tripulante
 * @param cpf CPF do tripulante
 * @param data Data de nascimento
 * @param telefone Telefone de contato
 * @param genero Gênero (string)
 * @param cargo Cargo exercido (PILOTO ou COMISSARIO)
 * @param horas Quantidade de horas trabalhadas
 * @param salario Salário do tripulante
 * @return Ponteiro para o tripulante criado
 */
tTripulante *criaTripulante(char *nome, char *cpf, tData *data, char *telefone, char *genero, char *cargo, int horas, float salario);

/**
 * @brief Lê os dados de um tripulante da entrada padrão
 * @return Ponteiro para o tripulante lido
 */
tTripulante *leTripulante();

/**
 * @brief Imprime todas as informações de um tripulante
 * @param t Ponteiro para o tripulante
 */
void imprimeTripulante(tTripulante *t);

/**
 * @brief Libera toda a memória associada a um tripulante
 * @param t Ponteiro para o tripulante
 */
void deslocaTripulante(tTripulante *t);

/**
 * @brief Retorna o CPF do tripulante
 * @param t Ponteiro para o tripulante
 * @return String com o CPF
 */
char *getCpfTripulante(tTripulante *t);

/**
 * @brief Retorna o nome do tripulante
 * @param t Ponteiro para o tripulante
 * @return String com o nome
 */
char *getNomeTripulante(tTripulante *t);

/**
 * @brief Retorna o telefone do tripulante
 * @param t Ponteiro para o tripulante
 * @return String com o telefone
 */
char *getTelefoneTripulante(tTripulante *t);

/**
 * @brief Retorna o gênero do tripulante
 * @param t Ponteiro para o tripulante
 * @return String com o gênero
 */
char *getGeneroTripulante(tTripulante *t);

/**
 * @brief Retorna o cargo do tripulante
 * @param t Ponteiro para o tripulante
 * @return String com o cargo
 */
char *getCargoTripulante(tTripulante *t);

int getHorasTrabalhadas(tTripulante *t);

/**
 * @brief Retorna o salário do tripulante
 * @param t Ponteiro para o tripulante
 * @return Salário
 */
float getSalarioTripulante(tTripulante *t);

/**
 * @brief Retorna a data de nascimento do tripulante
 * @param t Ponteiro para o tripulante
 * @return Ponteiro para a data de nascimento
 */
tData *getNascimentoTripulante(tTripulante *t);

/**
 * @brief Retorna a quantidade de reservas de um tripulante
 * @param t Ponteiro para o tripulante
 * @return Número de reservas
 */
int getQtdReservas(tTripulante *t);

/**
 * @brief Define a quantidade de reservas de um tripulante
 * @param t Ponteiro para o tripulante
 * @param qtd Nova quantidade de reservas
 */
void setQtdReservas(tTripulante *t, int qtd);

/**
 * @brief Copia a quantidade de reservas de um tripulante para outro
 * @param orig Tripulante de origem
 * @param novo Tripulante de destino
 */
void copiaQtdReservas(tTripulante *orig, tTripulante *novo);

int getHorasTrabalhadas(tTripulante *t);
void setHorasTrabalhadas(tTripulante *t, int horas);
#endif
