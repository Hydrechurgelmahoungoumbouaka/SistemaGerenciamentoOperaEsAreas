#ifndef _DATA_H
#define _DATA_H

/* Tipo abstrato de dado que representa uma data */
typedef struct Data tData;

tData *inicializaData();
/// @brief Cria uma nova data alocada dinamicamente.
/// @return Ponteiro para uma estrutura tData inicializada.
tData *criaData(int dia,int mes,int ano);

/// @brief Lê uma data da entrada padrão (ex: dia, mês e ano).
/// @return Ponteiro para a estrutura tData preenchida com os valores lidos.
tData *leData();

/// @brief Imprime uma data no formato definido pela implementação.
/// @param d Ponteiro para a data que será impressa.
void imprimeData(tData *d);

/// @brief Compara duas datas.
/// @param d1 Ponteiro para a primeira data.
/// @param d2 Ponteiro para a segunda data.
/// @return Valor negativo se d1 < d2, zero se d1 == d2,
///         ou valor positivo se d1 > d2.
int comparaData(tData *d1, tData *d2);

/// @brief Calcula a diferença entre duas datas.
/// @param fim Ponteiro para a data final.
/// @param inicio Ponteiro para a data inicial.
/// @return Diferença entre as datas (por exemplo, em dias),
///         conforme a regra definida na implementação.
int calculaDiferenteData(tData *fim, tData *inicio);

/// @brief Libera a memória alocada para uma data.
/// @param d Ponteiro para a data a ser desalocada.
void liberaData(tData *d);
tData *CopiaData(tData *d);

#endif
