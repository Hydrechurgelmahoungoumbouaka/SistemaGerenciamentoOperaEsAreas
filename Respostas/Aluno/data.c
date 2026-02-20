#include <stdio.h>
#include <stdlib.h>

#include "data.h"
/* Tipo abstrato de dado que representa uma data */
struct Data
{
    int dia, mes, ano;
};

tData *inicializaData()
{
    tData *d = (tData *)malloc(sizeof(tData));
    d->ano = 0;
    d->mes = 0;
    d->dia = 0;
    return d;
}
/// @brief Cria uma nova data alocada dinamicamente.
/// @return Ponteiro para uma estrutura tData inicializada.
tData *criaData(int dia, int mes, int ano)
{
    tData *d = (tData *)malloc(sizeof(tData));
    if (d == NULL)
    {
        printf("Erro ao alocar memoria para data.\n");
        exit(1);
    }

    if (d != NULL)
    {
        d->dia = dia;
        d->mes = mes;
        d->ano = ano;
    }
    else
    {
        exit(1);
    }

    return d;
}

/// @brief Lê uma data da entrada padrão (ex: dia, mês e ano).
/// @return Ponteiro para a estrutura tData preenchida com os valores lidos.
tData *leData()
{
    int dia, mes, ano;
    
    /* exemplo da entrada dd/mm/aaaa*/
    scanf("%d/%d/%d", &dia, &mes, &ano);
    scanf("%*c");
    tData *a = criaData(dia, mes, ano);
    return a;
}

/// @brief Imprime uma data no formato definido pela implementação.
/// @param d Ponteiro para a data que será impressa.
void imprimeData(tData *d)
{
    if (d == NULL)
    {
        printf("Data invalida!\n");
        exit(1);
    }
    if (d != NULL)
    {
        printf("%d/%d/%d\n", d->dia, d->mes, d->ano);
    }
}

/// @brief Compara duas datas.
/// @param d1 Ponteiro para a primeira data.
/// @param d2 Ponteiro para a segunda data.
/// @return Valor negativo se d1 < d2, zero se d1 == d2,
///         ou valor positivo se d1 > d2.
int comparaData(tData *d1, tData *d2)
{
    if (d1->dia < d2->dia && d1->mes < d2->mes && d1->ano < d2->ano)
    {
        return -1;
    }
    else if (d1->dia > d2->dia && d1->mes > d2->mes && d1->ano > d2->ano)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

/// @brief Calcula a diferença entre duas datas.
/// @param fim Ponteiro para a data final.
/// @param inicio Ponteiro para a data inicial.
/// @return Diferença entre as datas (por exemplo, em dias),
///         conforme a regra definida na implementação.
int calculaDiferenteData(tData *fim, tData *inicio)
{
    int diff = inicio->ano - fim->ano;

    if (inicio->mes < fim->mes ||
        (inicio->mes == fim->mes && inicio->dia < fim->dia))
    {
        diff--;
    }
    return diff;
}

/// @brief Libera a memória alocada para uma data.
/// @param d Ponteiro para a data a ser desalocada.
void liberaData(tData *d)
{
    if (d != NULL)
    {
        free(d);
    }
}
tData *CopiaData(tData *d)
{
    tData *novadata = inicializaData();
    novadata->dia = d->dia;
    novadata->mes = d->mes;
    novadata->ano = d->ano;
    return novadata;
}