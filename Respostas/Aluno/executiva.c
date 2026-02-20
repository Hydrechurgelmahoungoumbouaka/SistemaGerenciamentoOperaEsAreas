#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "executiva.h"
/*
 * Executiva:
 * - Nº de bagagens despachadas (inteiro)
 * - Necessita de refeição especial ("SIM" ou "NAO")
 * - Acesso ao lounge ("SIM" ou "NAO")
 */

#define TAM_REFEICAO_ESPECIAL 4
#define TAM_ACESSO_LOUNGE 4

struct Executiva
{
    int nBagagens;
    char *refeicaoEspecial;
    char *acessoLounge;
};

/**
 * @brief Cria uma nova reserva do tipo Executiva
 * @param nBagagens Número de bagagens despachadas
 * @param refeicaoEspecial String indicando refeição especial ("SIM" ou "NAO")
 * @param acessoLounge String indicando acesso ao lounge ("SIM" ou "NAO")
 * @return Ponteiro para a reserva Executiva criada
 */
tExecutiva *criaExecutiva(int nBagagens, char *refeicaoEspecial, char *acessoLounge)
{
    tExecutiva *ex = (tExecutiva *)malloc(sizeof(tExecutiva));
    if (ex == NULL)
    {
        printf("Erro ao alocar memoria para Executiva!\n");
        exit(1);
    }
    if (ex != NULL)
    {
        ex->nBagagens = nBagagens;
        ex->refeicaoEspecial = strdup(refeicaoEspecial);
        ex->acessoLounge = strdup(acessoLounge);
    }
    else
    {
        exit(1);
    }

    return ex;
}

/**
 * @brief Lê os dados de uma reserva Executiva da entrada padrão
 * @return Ponteiro para a nova reserva criada
 */
tExecutiva *leExecutiva()
{
    int nBagagens;
    char refeicaoEspecial[TAM_REFEICAO_ESPECIAL];
    char acessoLounge[TAM_ACESSO_LOUNGE];
    scanf("%d %s %s", &nBagagens, refeicaoEspecial, acessoLounge);
    scanf("%*c");

    return criaExecutiva(nBagagens, refeicaoEspecial, acessoLounge);
}

/**
 * @brief Imprime os detalhes de uma reserva do tipo Executiva
 * @param dado Ponteiro genérico para uma reserva Executiva
 */
void imprimeExecutiva(void *dado)
{
    tExecutiva *ex = (tExecutiva *)dado;
    char tipo = getTipoExecutiva();
    if (tipo == 'X')
    {
        printf("- Tipo: EXECUTIVA\n");
        printf("- Numero de Bagagens: %d\n", ex->nBagagens);
        printf("- Refeicao Especial: %s\n", ex->refeicaoEspecial);
        printf("- Acesso ao Lounge: %s\n", ex->acessoLounge);
    }
}

/**
 * @brief Desaloca a memória associada a uma reserva Executiva
 * @param dado Ponteiro genérico para a reserva
 */
void desalocaExecutiva(void *dado)
{
    tExecutiva *ex = (tExecutiva *)dado;

    if (ex != NULL)
    {
        free(ex->refeicaoEspecial);
        free(ex->acessoLounge);
        free(ex);
    }
}

/**
 * @brief Obtém o número de bagagens de uma reserva Executiva
 * @param dado Ponteiro genérico para a reserva
 * @return Número de bagagens
 */
int getNumBagagensExecutiva(void *dado)
{
    tExecutiva *ex = (tExecutiva *)dado;
    return (ex->nBagagens);
}

/**
 * @brief Calcula o preço final de uma reserva do tipo Executiva.
 *
 * A reserva Executiva adiciona 30% ao preço base do voo e cobra uma taxa
 * adicional de R$50,00 por cada bagagem despachada.
 *
 * @param dado Ponteiro genérico para a reserva Executiva (void *).
 *             Deve ser convertido internamente para (tExecutiva *).
 * @param precoVoo Preço base do voo.
 *
 * @return O preço final da reserva Executiva, incluindo o acréscimo de 30%
 *         e a taxa por bagagem despachada.
 */
float calculaPrecoExecutiva(void *dado, float precoVoo)
{
    tExecutiva *ex = (tExecutiva *)dado;
    float precoBase = precoVoo * 1.30; // adiciona 30%
    float taxaBagagem = ex->nBagagens * 50;
    return precoBase + taxaBagagem;
}

/**
 * @brief Obtém o tipo da reserva Executiva
 * @return 'X'
 */
char getTipoExecutiva()
{
    return 'X';
}
