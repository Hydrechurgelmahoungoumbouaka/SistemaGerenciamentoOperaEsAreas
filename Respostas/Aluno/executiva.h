#ifndef _EXECUTIVA_H_
#define _EXECUTIVA_H_

/*
 * Executiva:
 * - Nº de bagagens despachadas (inteiro)
 * - Necessita de refeição especial ("SIM" ou "NAO")
 * - Acesso ao lounge ("SIM" ou "NAO")
 */

#define TAM_REFEICAO_ESPECIAL 4 
#define TAM_ACESSO_LOUNGE 4

typedef struct Executiva tExecutiva;

/**
 * @brief Cria uma nova reserva do tipo Executiva
 * @param nBagagens Número de bagagens despachadas
 * @param refeicaoEspecial String indicando refeição especial ("SIM" ou "NAO")
 * @param acessoLounge String indicando acesso ao lounge ("SIM" ou "NAO")
 * @return Ponteiro para a reserva Executiva criada
 */
tExecutiva *criaExecutiva(int nBagagens, char *refeicaoEspecial, char *acessoLounge);

/**
 * @brief Lê os dados de uma reserva Executiva da entrada padrão
 * @return Ponteiro para a nova reserva criada
 */
tExecutiva *leExecutiva();

/**
 * @brief Imprime os detalhes de uma reserva do tipo Executiva
 * @param dado Ponteiro genérico para uma reserva Executiva
 */
void imprimeExecutiva(void *dado);

/**
 * @brief Desaloca a memória associada a uma reserva Executiva
 * @param dado Ponteiro genérico para a reserva
 */
void desalocaExecutiva(void *dado);

/**
 * @brief Obtém o número de bagagens de uma reserva Executiva
 * @param dado Ponteiro genérico para a reserva
 * @return Número de bagagens
 */
int getNumBagagensExecutiva(void *dado);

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
float calculaPrecoExecutiva(void *dado, float precoVoo);
/**
 * @brief Obtém o tipo da reserva Executiva
 * @return 'X'
 */
char getTipoExecutiva();

#endif // _EXECUTIVA_H_
