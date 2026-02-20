#ifndef _PRIME_H_
#define _PRIME_H_

/*
 * Prime:
 * - Nº de bagagens despachadas
 * - Tipo de refeição (COMPLETA, PARCIAL, NENHUMA)
 * - Necessita de motorista ("SIM" ou "NAO")
 */

#define TAM_MOTORISTA 10
#define TAM_REFEICAO 10

typedef struct Prime tPrime;

/**
 * @brief Cria uma nova reserva do tipo Prime
 * @param nBagagens Número de bagagens despachadas
 * @param refeicao Tipo de refeição (enum TipoRefeicao)
 * @param motorista "SIM" ou "NAO"
 * @return Ponteiro para a nova reserva Prime criada
 */
tPrime *criaPrime(int nBagagens, char *refeicao, char *motorista);

/**
 * @brief Lê os dados de uma reserva Prime da entrada padrão
 * @return Ponteiro para a nova reserva Prime criada
 */
tPrime *lePrime();

/**
 * @brief Imprime os detalhes de uma reserva Prime
 * @param dado Ponteiro genérico para a reserva Prime
 */
void imprimePrime(void *dado);

/**
 * @brief Desaloca a memória associada a uma reserva Prime
 * @param dado Ponteiro genérico para a reserva Prime
 */
void desalocaPrime(void *dado);

/**
 * @brief Obtém o número de bagagens permitidas em uma reserva do tipo Prime
 * @param dado Ponteiro genérico para a reserva
 * @return Número de bagagens despachadas
 */
int getNumBagagensPrime(void *dado);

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
float calculaPrecoPrime(void *dado, float precoVoo);

/**
 * @brief Obtém o tipo da reserva do tipo Prime
 * @return 'P'
 */
char getTipoPrime();

#endif // _PRIME_H_
