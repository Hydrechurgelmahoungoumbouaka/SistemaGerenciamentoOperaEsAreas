#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "listaPassageiro.h"
#include "passageiro.h"
#include "data.h"

struct ListaPassageiro
{
    tPassageiro **pas;
    int qtdPassageiro;
    int qtdMaxPassageiro;
};

/* ================== CRIAÇÃO E DESTRUIÇÃO ================== */

tListaPassageiro *criaListaPassageiro()
{
    tListaPassageiro *lp = malloc(sizeof(tListaPassageiro));
    if (!lp)
    {
        printf("Erro ao alocar memoria para lista de passageiros.\n");
        exit(1);
    }

    lp->qtdMaxPassageiro = 2;
    lp->qtdPassageiro = 0;
    lp->pas = malloc(lp->qtdMaxPassageiro * sizeof(tPassageiro *));
    return lp;
}

void desalocaListaPassageiro(tListaPassageiro *lp)
{
    if (!lp)
        return;

    for (int i = 0; i < lp->qtdPassageiro; i++)
    {
        deslocaPassageiro(lp->pas[i]);
    }

    free(lp->pas);
    free(lp);
}

/* ================== INSERÇÃO E BUSCA ================== */

void inserePassageiroLista(tListaPassageiro *lp, tPassageiro *p)
{
    if (lp->qtdPassageiro == lp->qtdMaxPassageiro)
    {
        lp->qtdMaxPassageiro *= 2;
        lp->pas = (tPassageiro **)realloc(lp->pas, lp->qtdMaxPassageiro * sizeof(tPassageiro *));
        if (!lp->pas)
        {
            printf("Erro ao realocar memoria para passageiros.\n");
            exit(1);
        }
    }

    if (comparaCPFPassageiro(lp, getCpfPassageiro(p)) == 0)
    {
        lp->pas[lp->qtdPassageiro++] = p;
    }
    else
    {
        deslocaPassageiro(p);
    }
}

tPassageiro *buscaPassageiroCPF(tListaPassageiro *lp, const char *cpf)
{
    for (int i = 0; i < lp->qtdPassageiro; i++)
    {
        if (strcmp(getCpfPassageiro(lp->pas[i]), cpf) == 0)
        {
            return lp->pas[i];
        }
    }
    return NULL;
}

int comparaCPFPassageiro(tListaPassageiro *lp, char *cpf)
{
    for (int i = 0; i < lp->qtdPassageiro; i++)
    {
        if (strcmp(getCpfPassageiro(lp->pas[i]), cpf) == 0)
        {
            return 1;
        }
    }
    return 0;
}

/* ================== ACESSORES ================== */

int getQtdPassageirosCadastrados(tListaPassageiro *lp)
{
    return (lp->qtdPassageiro);
}

tPassageiro *getPassageiroNaLista(tListaPassageiro *lp, int i)
{
    return (lp->pas[i]);
}

/* ================== CÓPIA DA LISTA ================== */

tListaPassageiro *copiaListaPassageiro(tListaPassageiro *lp)
{
    tListaPassageiro *nova = criaListaPassageiro();

    for (int i = 0; i < lp->qtdPassageiro; i++)
    {
        tPassageiro *orig = lp->pas[i];

        tData *data = CopiaData(getNascimentoPassageiro(orig));

        tPassageiro *novo = criaPassageiro(
            getNomePassageiro(orig),
            getCpfPassageiro(orig),
            data,
            getTelefonePassageiro(orig),
            getGeneroPassageiro(orig),
            getFidelidadePassageiro(orig));

        AtualizaQtdReserva(orig, novo);

        inserePassageiroLista(nova, novo);
    }

    return nova;
}

/* ================== RANKING ================== */

void trocaPosicaoPassageiros(tListaPassageiro *lp, int i)
{
    tPassageiro *tmp = lp->pas[i];
    lp->pas[i] = lp->pas[i + 1];
    lp->pas[i + 1] = tmp;
}

void rankingPassageiro(tListaPassageiro *lp)
{
    tListaPassageiro *ordenada = copiaListaPassageiro(lp);

    for (int i = 0; i < ordenada->qtdPassageiro - 1; i++)
    {
        for (int j = 0; j < ordenada->qtdPassageiro - i - 1; j++)
        {
            int r1 = getReservasSolicitados(ordenada->pas[j]);
            int r2 = getReservasSolicitados(ordenada->pas[j + 1]);

            if (r1 < r2 ||
                (r1 == r2 &&
                 strcmp(getNomePassageiro(ordenada->pas[j]),
                        getNomePassageiro(ordenada->pas[j + 1])) > 0))
            {
                trocaPosicaoPassageiros(ordenada, j);
            }
        }
    }

    notificaRankingPassageiro(ordenada);
    desalocaListaPassageiro(ordenada);
}

/* ================== IMPRESSÃO ================== */

void notificaListaPassageiro(tListaPassageiro *lp)
{
    printf("================================\n");
    printf("===== Banco de Passageiros =====\n");
    printf("================================\n");

    for (int i = 0; i < lp->qtdPassageiro; i++)
    {
        imprimePassageiro(lp->pas[i]);
        printf("======================\n");
    }
}

void notificaRankingPassageiro(tListaPassageiro *lp)
{
    printf("================================\n");
    printf("===== Ranking Passageiros =====\n");
    printf("================================\n");

    for (int i = 0; i < lp->qtdPassageiro; i++)
    {
        imprimePassageiro(lp->pas[i]);
        printf("======================\n");
    }
    printf("================================\n");
}

/* ================== ESTATÍSTICAS ================== */

int mediaIdadePassageiros(tListaPassageiro *lp)
{
    if (lp->qtdPassageiro == 0)
        return 0;

    tData *hoje = criaData(10, 12, 2025);
    int soma = 0;

    for (int i = 0; i < lp->qtdPassageiro; i++)
        soma += calculaDiferenteData(
            getNascimentoPassageiro(lp->pas[i]), hoje);

    liberaData(hoje);
    return soma / lp->qtdPassageiro;
}
