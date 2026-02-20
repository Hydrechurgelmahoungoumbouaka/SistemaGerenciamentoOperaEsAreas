#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "prime.h"
/*
 * Prime:
 * - Nº de bagagens despachadas
 * - Tipo de refeição (COMPLETA, PARCIAL, NENHUMA)
 * - Necessita de motorista ("SIM" ou "NAO")
 */

struct Prime
{
    int nBagagens;
    char refeicao[TAM_REFEICAO];
    char motorista[TAM_MOTORISTA];
};

/**
 * @brief Cria uma nova reserva do tipo Prime
 * @param nBagagens Número de bagagens despachadas
 * @param refeicao Tipo de refeição (enum TipoRefeicao)
 * @param motorista "SIM" ou "NAO"
 * @return Ponteiro para a nova reserva Prime criada
 */
tPrime *criaPrime(int nBagagens, char *refeicao, char *motorista)
{
    tPrime *p = (tPrime *)malloc(sizeof(tPrime));
    if (p == NULL)
    {
        printf("Erro ao alocar memoria para prime!\n");
        exit(1);
    }
    if (p != NULL)
    {
        p->nBagagens = nBagagens;
        strcpy(p->refeicao, refeicao);
        strcpy(p->motorista, motorista);
    }
    else
    {
        exit(1);
    }

    return p;
}

/**
 * @brief Lê os dados de uma reserva Prime da entrada padrão
 * @return Ponteiro para a nova reserva Prime criada
 */
tPrime *lePrime()
{
    int nBagagens;
    char refeicao[TAM_REFEICAO];
    char motorista[TAM_MOTORISTA];

    scanf("%d %s %s", &nBagagens, refeicao, motorista);
    scanf("%*c");
    tPrime *p = criaPrime(nBagagens, refeicao, motorista);
    return p;
}

/**
 * @brief Imprime os detalhes de uma reserva Prime
 * @param dado Ponteiro genérico para a reserva Prime
 */
void imprimePrime(void *dado)
{
    
    tPrime *p = (tPrime *)dado;
    char tipo = getTipoPrime();
    if (tipo == 'P')
    {
        printf("- Tipo: PRIME\n");
        printf("- Numero de Bagagens: %d\n", p->nBagagens);
        printf("- Refeicao: %s\n", p->refeicao);
        printf("- Motorista: %s\n", p->motorista);
    }
}

/**
 * @brief Desaloca a memória associada a uma reserva Prime
 * @param dado Ponteiro genérico para a reserva Prime
 */
void desalocaPrime(void *dado)
{
    tPrime *p = (tPrime *)dado;
    if (p != NULL)
    {
        free(p);
    }
}

/**
 * @brief Obtém o número de bagagens permitidas em uma reserva do tipo Prime
 * @param dado Ponteiro genérico para a reserva
 * @return Número de bagagens despachadas
 */
int getNumBagagensPrime(void *dado)
{
    tPrime *p = (tPrime *)dado;
    return (p->nBagagens);
}

/**
 * @brief Calcula o preço final de uma reserva do tipo Prime.
 *
 * A reserva Prime adiciona 70% ao preço base do voo e cobra uma taxa
 * adicional de R$50,00 por cada bagagem despachada.
 *
 * @param dado Ponteiro genérico para a reserva Prime (void *).
 *             Deve ser convertido internamente para (tPrime *).
 * @param precoVoo Preço base do voo.
 *
 * @return O preço final da reserva Prime, incluindo o acréscimo de 70%
 *         e a taxa por bagagem despachada.
 */
float calculaPrecoPrime(void *dado, float precoVoo)
{
    
    tPrime *p = (tPrime *)dado;
    float precoBase = precoVoo * 1.70;
    float taxaBagagem = p->nBagagens * 50;
    return precoBase + taxaBagagem;
}

/**
 * @brief Obtém o tipo da reserva do tipo Prime
 * @return 'P'
 */
char getTipoPrime()
{
    return 'P';
}
