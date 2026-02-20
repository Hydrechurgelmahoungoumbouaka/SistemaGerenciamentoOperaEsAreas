#include "economica.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define TAM_ASSENTO_ESPECIAL 4

struct Economica
{
    int nBagagens;
    char *assentoEspecial;
};

/**
 * @brief Cria uma nova reserva do tipo Econômica
 * @param nBagagens Número de bagagens permitidas
 * @param assentoEspecial Assento especial solicitado
 * @return Ponteiro para a nova reserva criada
 */
Economica *criaEconomica(int nBagagens, char *assentoEspecial)
{
    Economica *eco = (Economica *)malloc(sizeof(Economica));
    if (eco == NULL)
    {
        printf("Erro ao alocar memoria para economica.\n");
        exit(1);
    }

    if (eco != NULL)
    {
        eco->nBagagens = nBagagens;
        eco->assentoEspecial = strdup(assentoEspecial);
    }
    else
    {
        exit(1);
    }

    return eco;
}

/**
 * @brief Lê os dados de uma reserva do tipo Econômica a partir da entrada padrão de acordo com a especificação do trabalho
 * @return Ponteiro para a nova reserva criada
 */
Economica *leEconomica()
{
    int nBagagens;
    char assentoEspecial[TAM_ASSENTO_ESPECIAL];
    scanf("%d %s", &nBagagens, assentoEspecial);
    scanf("%*c");

    return criaEconomica(nBagagens, assentoEspecial);
}

/**
 * @brief Imprime os detalhes de uma reserva do tipo Econômica
 * @param dado Ponteiro genérico para a reserva do tipo Econômica
 */
void imprimeEconomica(void *dado)
{
    Economica *eco = (Economica *)dado;
    char tipo = getTipoEconomica();
    if (tipo == 'E')
    {
        printf("- Tipo: ECONOMICA\n");
        printf("- Numero de Bagagens: %d\n", eco->nBagagens);
        printf("- Assento Especial: %s\n", eco->assentoEspecial);
    }
}
/**
 * @brief Desaloca a memória associada a uma reserva do tipo Econômica
 * @param dado Ponteiro genérico para a reserva do tipo Econômica
 */
void desalocaEconomica(void *dado)
{
    Economica *eco = (Economica *)dado;
    if (eco != NULL)
    {
        free(eco->assentoEspecial);
        free(eco);
    }
}

/**
 * @brief Obtém o número de bagagens permitidas em uma reserva do tipo Econômica
 * @param dado Ponteiro genérico para a reserva do tipo Econômica
 * @return Número de bagagens permitidas
 */
int getNumBagagensEconomica(void *dado)
{
    Economica *eco = (Economica *)dado;
    return eco->nBagagens;
}

/**
 * @brief Obtém o tipo da reserva do tipo Econômica
 * @return Caractere representando o tipo da reserva ('E' para Econômica)
 */
char getTipoEconomica()
{
    return 'E';
}
