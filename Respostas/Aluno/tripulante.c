#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tripulante.h"

/**
 * Estrutura que representa um Tripulante
 * Contém dados pessoais e profissionais
 */
struct Tripulante
{
    char nome[TAM_NOME];         // Nome completo do tripulante
    char cpf[TAM_CPF];           // CPF do tripulante
    tData *data;                 // Data de nascimento
    char telefone[TAM_TELEFONE]; // Telefone de contato
    char genero[TAM_GENERO];     // Gênero (string)
    char cargo[TAM_CARGO];       // Cargo exercido (PILOTO ou COMISSARIO)
    int horas;                   // Horas trabalhadas
    float salario;               // Salário do tripulante
    int qtdReservas;             // quantidade de reserva
};

/**
 * @brief Cria um tripulante e inicializa seus dados
 * @param nome Nome do tripulante
 * @param cpf CPF do tripulante
 * @param data Data de nascimento
 * @param telefone Telefone de contato
 * @param genero Gênero do tripulante
 * @param cargo Cargo do tripulante
 * @param horas Horas trabalhadas
 * @param salario Salário do tripulante
 * @return Ponteiro para o tripulante criado
 */
tTripulante *criaTripulante(char *nome, char *cpf, tData *data, char *telefone, char *genero, char *cargo, int horas, float salario)
{
    tTripulante *t = (tTripulante *)malloc(sizeof(tTripulante));

    if (t == NULL)
    {
        printf("Erro ao alocar memoria para o tripulante.\n");
        exit(1);
    }

    if (t != NULL)
    {
        strcpy(t->nome, nome);
        strcpy(t->cpf, cpf);
        t->data = data;
        strcpy(t->telefone, telefone);
        strcpy(t->genero, genero);
        strcpy(t->cargo, cargo);

        t->horas = horas;
        t->salario = salario;
        t->qtdReservas = 0;
    }
    else
    {
        exit(1);
    }

    return t;
}

/**
 * @brief Lê os dados de um tripulante da entrada padrão
 * @return Ponteiro para o tripulante criado
 */
tTripulante *leTripulante()
{
    char nome[TAM_NOME];
    char cpf[TAM_CPF];
    char telefone[TAM_TELEFONE];
    char genero[TAM_GENERO];
    char cargo[TAM_CARGO];
    int horas;
    float salario;

    scanf("%[^\n]\n", nome);
    scanf("%[^\n]\n", cpf);
    tData *data = leData();
    scanf("%[^\n]\n", telefone);
    scanf("%[^\n]\n", genero);
    scanf("%[^\n]\n", cargo);
    scanf("%d\n", &horas);
    scanf("%f\n", &salario);

    tTripulante *t = criaTripulante(nome, cpf, data, telefone, genero, cargo, horas, salario);
    return t;
}

/**
 * @brief Imprime as informações de um tripulante
 * @param t Ponteiro para o tripulante
 */
void imprimeTripulante(tTripulante *t)
{
    if (t == NULL)
    {
        printf("Tripulante invalido!\n");
        exit(1);
    }

    if (t != NULL)
    {
        printf("- Nome: %s\n", t->nome);
        printf("- CPF: %s\n", t->cpf);
        printf("- Data de Nascimento: ");
        imprimeData(t->data);
        printf("- Telefone: %s\n", t->telefone);
        printf("- Genero: %s\n", t->genero);
        printf("- Cargo: %s\n", t->cargo);
        printf("- Horas Trabalhadas: %d\n", t->horas);
        printf("- Salario: %.2f\n", t->salario);
    }
    else
    {
        exit(1);
    }
}

/**
 * @brief Libera a memória associada a um tripulante
 * @param t Ponteiro para o tripulante
 */
void deslocaTripulante(tTripulante *t)
{
    if (t != NULL)
    {
        liberaData(t->data);
        free(t);
    }
}

/**
 * @brief Retorna o CPF do tripulante
 * @param t Ponteiro para o tripulante
 * @return String com o CPF
 */
char *getCpfTripulante(tTripulante *t)
{
    return (t->cpf);
}

/**
 * @brief Retorna o nome do tripulante
 * @param t Ponteiro para o tripulante
 * @return String com o nome
 */
char *getNomeTripulante(tTripulante *t)
{
    return (t->nome);
}

/**
 * @brief Retorna o telefone do tripulante
 * @param t Ponteiro para o tripulante
 * @return String com o telefone
 */
char *getTelefoneTripulante(tTripulante *t)
{
    return (t->telefone);
}

/**
 * @brief Retorna o gênero do tripulante
 * @param t Ponteiro para o tripulante
 * @return String com o gênero
 */
char *getGeneroTripulante(tTripulante *t)
{
    return (t->genero);
}

/**
 * @brief Retorna o cargo do tripulante
 * @param t Ponteiro para o tripulante
 * @return String com o cargo
 */
char *getCargoTripulante(tTripulante *t)
{
    return (t->cargo);
}
int getHorasTrabalhadas(tTripulante *t)
{
    return (t->horas);
}

/**
 * @brief Retorna o salário do tripulante
 * @param t Ponteiro para o tripulante
 * @return Salário
 */
float getSalarioTripulante(tTripulante *t)
{
    return (t->salario);
}

/**
 * @brief Retorna a data de nascimento do tripulante
 * @param t Ponteiro para o tripulante
 * @return Ponteiro para a data de nascimento
 */
tData *getNascimentoTripulante(tTripulante *t)
{
    return (t->data);
}

/**
 * @brief Retorna a quantidade de reservas de um tripulante
 * @param t Ponteiro para o tripulante
 * @return Número de reservas
 */
int getQtdReservas(tTripulante *t)
{
    if (t == NULL)
        return 0;
    return (t->qtdReservas);
}

/**
 * @brief Define a quantidade de reservas de um tripulante
 * @param t Ponteiro para o tripulante
 * @param qtd Nova quantidade de reservas
 */
void setQtdReservas(tTripulante *t, int qtd)
{
    if (t != NULL)
    {
        t->qtdReservas = qtd;
    }
}

/**
 * @brief Copia a quantidade de reservas de um tripulante para outro
 * @param orig Tripulante de origem
 * @param novo Tripulante de destino
 */
void copiaQtdReservas(tTripulante *orig, tTripulante *novo)
{
    if (orig != NULL && novo != NULL)
    {
        novo->qtdReservas = orig->qtdReservas;
    }
}

void setHorasTrabalhadas(tTripulante *t, int horas)
{
    t->horas = horas;
}