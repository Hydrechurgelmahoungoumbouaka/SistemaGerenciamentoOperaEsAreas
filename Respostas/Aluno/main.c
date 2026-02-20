#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "data.h"
#include "reserva.h"
#include "fila.h"
#include "economica.h"
#include "prime.h"
#include "executiva.h"
#include "listaPassageiro.h"
#include "listaTripulante.h"
#include "listaVoo.h"
#include "listaAeronave.h"
#include "gerencia.h"

int main()
{
    /* Criacao das estruturas principais do sistema */
    tListaPassageiro *lp = criaListaPassageiro();

    tListaTripulantes *lt = criaListaTripulantes();

    ListaAeronave *la = criaListaAeronave();

    ListaVoo *lv = criaListaVoo();

    Fila *f = criaFila();

    char operacao;

    scanf("%c\n", &operacao);

    while (operacao != 'F')
    {
        if (operacao == 'P')
        {
            tPassageiro *pas = lePassageiro();
            inserePassageiroLista(lp, pas);
        }
        else if (operacao == 'T')
        {
            tTripulante *tri = leTripulante();
            insereTripulanteLista(lt, tri);
        }
        else if (operacao == 'A')
        {
            tAeronave *a = leAeronave();
            insereAeronave(la, a);
        }
        else if (operacao == 'V')
        {

            tVoo *v = leVoo(la);
            insereVoo(lv, v);
        }
        else if (operacao == 'R')
        {
            leCadastraReserva(f);
        }

        else if (operacao == 'E')
        {

            realizaAcao(f, lp, lt, la, lv);
        }

        scanf("%c\n", &operacao);
    }

    desalocaFila(f);
    desalocaListaPassageiro(lp);
    desalocaListaTripulantes(lt);
    liberaListaAeronave(la);
    liberaListaVoo(lv);

    return 0;
}
