#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "listaTripulante.h"
#include "tripulante.h"
#include "data.h"

struct ListaTripulantes
{
    tTripulante **tri;
    int qtdTripulante;
    int qtdMaxTripulante;
};

/* ================= CRIAÇÃO E DESTRUIÇÃO ================= */

tListaTripulantes *criaListaTripulantes()
{
    tListaTripulantes *lt = malloc(sizeof(tListaTripulantes));
    if (!lt)
    {
        printf("Erro ao alocar memoria para lista de tripulantes.\n");
        exit(1);
    }

    lt->qtdMaxTripulante = 2;
    lt->qtdTripulante = 0;
    lt->tri = malloc(lt->qtdMaxTripulante * sizeof(tTripulante *));
    return lt;
}

void desalocaListaTripulantes(tListaTripulantes *lt)
{
    if (!lt)
        return;

    for (int i = 0; i < lt->qtdTripulante; i++)
        deslocaTripulante(lt->tri[i]);

    free(lt->tri);
    free(lt);
}

/* ================= INSERÇÃO E BUSCA ================= */

void insereTripulanteLista(tListaTripulantes *lt, tTripulante *t)
{
    if (lt->qtdTripulante == lt->qtdMaxTripulante)
    {
        lt->qtdMaxTripulante *= 2;
        lt->tri = realloc(lt->tri, lt->qtdMaxTripulante * sizeof(tTripulante *));
        if (!lt->tri)
        {
            printf("Erro ao realocar memoria para tripulantes.\n");
            exit(1);
        }
    }

    if (comparaCPFTripulantes(lt, getCpfTripulante(t)) == -1)
        lt->tri[lt->qtdTripulante++] = t;
    else
        deslocaTripulante(t);
}

int comparaCPFTripulantes(tListaTripulantes *lt, char *cpf)
{
    for (int i = 0; i < lt->qtdTripulante; i++)
        if (strcmp(getCpfTripulante(lt->tri[i]), cpf) == 0)
            return i;
    return -1;
}

tTripulante *getTripulanteNaLista(tListaTripulantes *lt, int i)
{
    if (i < 0 || i >= lt->qtdTripulante)
        return NULL;
    return lt->tri[i];
}

int getQtdTripulantesCadastrados(tListaTripulantes *lt)
{
    return lt->qtdTripulante;
}

/* ================= CONTABILIZAÇÃO ================= */

void contabilizaHorasTripulantes(tListaTripulantes *lt, char *cpf, int horas)
{
    if (!lt || !cpf || horas < 0)
        return;

    for (int i = 0; i < lt->qtdTripulante; i++)
    {
        if (strcmp(getCpfTripulante(lt->tri[i]), cpf) == 0)
        {
            setHorasTrabalhadas(lt->tri[i], getHorasTrabalhadas(lt->tri[i]) + horas);
            return;
        }
    }
}

/* ================= CÓPIA ================= */

void trocaTripulantes(tListaTripulantes *lt, int i)
{
    tTripulante *tmp = lt->tri[i];
    lt->tri[i] = lt->tri[i + 1];
    lt->tri[i + 1] = tmp;
}

tListaTripulantes *copiaListaTripulantes(tListaTripulantes *lt)
{
    tListaTripulantes *nova = criaListaTripulantes();

    for (int i = 0; i < lt->qtdTripulante; i++)
    {
        tTripulante *orig = lt->tri[i];
        tData *data = CopiaData(getNascimentoTripulante(orig));

        tTripulante *novo = criaTripulante(
            getNomeTripulante(orig),
            getCpfTripulante(orig),
            data,
            getTelefoneTripulante(orig),
            getGeneroTripulante(orig),
            getCargoTripulante(orig),
            getHorasTrabalhadas(orig),
            getSalarioTripulante(orig));
        insereTripulanteLista(nova, novo);
    }

    return nova;
}

/* ================= RANKING ================= */

void rankingTripulantes(tListaTripulantes *lt)
{
    tListaTripulantes *ordenada = copiaListaTripulantes(lt);

    for (int i = 0; i < ordenada->qtdTripulante - 1; i++)
    {
        for (int j = 0; j < ordenada->qtdTripulante - i - 1; j++)
        {
            int h1 = getHorasTrabalhadas(ordenada->tri[j]);
            int h2 = getHorasTrabalhadas(ordenada->tri[j + 1]);

            if (h1 < h2 || (h1 == h2 && strcmp(getNomeTripulante(ordenada->tri[j]), getNomeTripulante(ordenada->tri[j + 1])) > 0))
            {
                trocaTripulantes(ordenada, j);
            }
        }
    }
    notificaRankingTripulantes(ordenada);
    desalocaListaTripulantes(ordenada);
}

/* ================= IMPRESSÃO ================= */

void notificaListaTripulantes(tListaTripulantes *lt)
{
    printf("================================\n");
    printf("================================\n");
    printf("===== Banco de Tripulantes =====\n");
    printf("================================\n");

    for (int i = 0; i < lt->qtdTripulante; i++)
    {
        imprimeTripulante(lt->tri[i]);
        printf("======================\n");
    }
    printf("================================\n");
}

void notificaRankingTripulantes(tListaTripulantes *lt)
{
    printf("================================\n");
    printf("===== Ranking Tripulantes =====\n");
    printf("================================\n");

    for (int i = 0; i < lt->qtdTripulante; i++)
    {

        imprimeTripulante(lt->tri[i]);
        printf("======================\n");
    }
    printf("================================\n");
}

/* ================= MÉDIAS ================= */

int mediaHorasTripulantes(tListaTripulantes *lt)
{
    if (!lt || lt->qtdTripulante == 0)
        return 0;

    int soma = 0;
    for (int i = 0; i < lt->qtdTripulante; i++)
    {
        soma += getHorasTrabalhadas(lt->tri[i]);
    }

    return soma / lt->qtdTripulante;
}
int trocaPosicaoTripulantesNaLista(tListaTripulantes *lt, int i)
{
    return (lt->tri[i]);
}