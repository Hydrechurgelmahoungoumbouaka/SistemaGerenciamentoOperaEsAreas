#include "passageiro.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Estrutura que representa um Passageiro
 * Contém dados pessoais e informações adicionais
 */
struct Passageiro
{
    char nome[TAM_NOME];             // Nome completo do passageiro
    char cpf[TAM_CPF];               // CPF do passageiro
    tData *data;                     // Data de nascimento
    char telefone[TAM_TELEFONE];     // Telefone de contato
    char genero[TAM_GENERO];         // Gênero (string)
    char fidelidade[TAM_FIDELIDADE]; // Programa de fidelidade
    int qtdReserva;                  // quantidade de reserva
};

/**
 * @brief Cria um passageiro e inicializa seus dados
 * @param nome Nome do passageiro
 * @param cpf CPF do passageiro
 * @param data Data de nascimento
 * @param telefone Telefone de contato
 * @param genero Gênero do passageiro
 * @param fidelidade Programa de fidelidade
 * @return Ponteiro para o passageiro criado
 */
tPassageiro *criaPassageiro(char *nome, char *cpf, tData *data, char *telefone, char *genero, char *fidelidade)
{
    tPassageiro *p = (tPassageiro *)malloc(sizeof(tPassageiro));
    if (p == NULL)
    {
        printf("Erro ao alocar passageiro.\n");
        exit(1);
    }

    if (p != NULL)
    {
        strcpy(p->nome, nome);
        strcpy(p->cpf, cpf);
        p->data = data;
        strcpy(p->telefone, telefone);
        strcpy(p->genero, genero);
        strcpy(p->fidelidade, fidelidade);
        p->qtdReserva = 0;
    }
    else
    {
        exit(1);
    }

    return p;
}

/**
 * @brief Lê os dados de um passageiro da entrada padrão
 * @return Ponteiro para o passageiro criado
 */
tPassageiro *lePassageiro()
{
    char nome[TAM_NOME];
    char cpf[TAM_CPF];
    char telefone[TAM_TELEFONE];
    char genero[TAM_GENERO];
    char fidelidade[TAM_FIDELIDADE];

    scanf("%[^\n]\n", nome);
    scanf("%[^\n]\n", cpf);
    tData *data = leData();
    scanf("%[^\n]\n", telefone);
    scanf("%[^\n]\n", genero);
    scanf("%[^\n]\n", fidelidade);

    tPassageiro *p = criaPassageiro(nome, cpf, data, telefone, genero, fidelidade);
    return p;
}

/**
 * @brief Imprime as informações de um passageiro
 * @param p Ponteiro para o passageiro
 */
void imprimePassageiro(tPassageiro *p)
{
    if (p == NULL)
    {
        printf("Passageiro invalido.\n");
        exit(1);
    }

    if (p != NULL)
    {
        printf("- Nome: %s\n", p->nome);
        printf("- CPF: %s\n", p->cpf);
        printf("- Data de Nascimento: ");
        imprimeData(p->data);
        printf("- Telefone: %s\n", p->telefone);
        printf("- Genero: %s\n", p->genero);
        printf("- Classe: %s\n", p->fidelidade);
        printf("- Reservas Confirmadas: %d\n", p->qtdReserva);
    }
    else
    {
        exit(1);
    }
}

/**
 * @brief Libera a memória associada a um passageiro
 * @param p Ponteiro para o passageiro
 */
void deslocaPassageiro(tPassageiro *p)
{
    if (p != NULL)
    {
        liberaData(p->data);
        free(p);
    }
}

/**
 * @brief Retorna o CPF do passageiro
 * @param p Ponteiro para o passageiro
 * @return String com o CPF
 */
char *getCpfPassageiro(tPassageiro *p)
{
    return (p->cpf);
}

/**
 * @brief Retorna o nome do passageiro
 * @param p Ponteiro para o passageiro
 * @return String com o nome
 */
char *getNomePassageiro(tPassageiro *p)
{
    return (p->nome);
}

/**
 * @brief Retorna o telefone do passageiro
 * @param p Ponteiro para o passageiro
 * @return String com o telefone
 */
char *getTelefonePassageiro(tPassageiro *p)
{
    return (p->telefone);
}

/**
 * @brief Retorna o gênero do passageiro
 * @param p Ponteiro para o passageiro
 * @return String com o gênero
 */
char *getGeneroPassageiro(tPassageiro *p)
{
    return (p->genero);
}

/**
 * @brief Retorna a data de nascimento do passageiro
 * @param p Ponteiro para o passageiro
 * @return Ponteiro para a data de nascimento
 */
tData *getNascimentoPassageiro(tPassageiro *p)
{
    return (p->data);
}

int getReservasSolicitados(tPassageiro *p)
{
    return (p->qtdReserva);
}
void AtualizaQtdReserva(tPassageiro *antigo, tPassageiro *novo)
{
    novo->qtdReserva = antigo->qtdReserva;
}

void AcrescentaReservaPassageiro(tPassageiro *p)
{
    p->qtdReserva = p->qtdReserva + 1;
}
char *getFidelidadePassageiro(tPassageiro *p)
{
    return (p->fidelidade);
}
float calculaDescontoPassagem(tPassageiro *p, float valorOriginal)
{
    if (!p)
        return valorOriginal;

    char *fidelidade = getFidelidadePassageiro(p);

    if (strcmp(fidelidade, "PRATA") == 0)
        return valorOriginal * 0.98; // 2% de desconto
    else if (strcmp(fidelidade, "OURO") == 0)
        return valorOriginal * 0.95; // 5% de desconto
    else                             // BRONZE ou outro
        return valorOriginal;
}
