#include "gerencia.h"
#include "listaPassageiro.h"
#include "listaTripulante.h"
#include "listaAeronave.h"
#include "listaVoo.h"
#include "data.h"
#include "reserva.h"
#include "fila.h"
#include "economica.h"
#include "executiva.h"
#include "prime.h"
#include "voo.h"
#include "aeronave.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Gerencia
{
    tListaPassageiro *listaPassageiros;
    tListaTripulantes *listaTripulantes;
    ListaAeronave *listaAeronaves;
    ListaVoo *listaVoos;
    Fila *filaReservas;
};

float calculaPrecoEconomica(void *dado, float precoVoo)
{
    Economica *eco = (Economica *)dado;
    float precoBase = precoVoo; // *1 é desnecessário
    float taxaBagagem = getNumBagagensEconomica(eco) * 50;
    return precoBase + taxaBagagem;
}

/* Cria e inicializa a gerência do sistema */
tGerencia *criaGerencia()
{
    tGerencia *g = (tGerencia *)malloc(sizeof(tGerencia));
    if (!g)
    {
        printf("Erro ao alocar memória para Gerencia.\n");
        exit(1);
    }

    g->listaPassageiros = criaListaPassageiro();
    g->listaTripulantes = criaListaTripulantes();
    g->listaAeronaves = criaListaAeronave();
    g->listaVoos = criaListaVoo();
    g->filaReservas = criaFila();

    return g;
}

/* Libera toda a memória da gerência */
void liberaGerencia(tGerencia *g)
{
    if (!g)
        return;

    desalocaListaPassageiro(g->listaPassageiros);
    desalocaListaTripulantes(g->listaTripulantes);
    liberaListaAeronave(g->listaAeronaves);
    liberaListaVoo(g->listaVoos);
    desalocaFila(g->filaReservas);

    free(g);
}

/* Lê uma reserva da entrada padrão e cadastra na fila */
void leCadastraReserva(Fila *f)
{
    char cpf[TAM_CPF];
    char codVoo[21];
    char tipoReserva[MAX_TAM_TIPO];

    scanf("%s %s %s", cpf, codVoo, tipoReserva);
    scanf("%*c");
    int malas;
    char opc1[10], opc2[10];

    scanf("%d", &malas);

    if (strcmp(tipoReserva, "ECONOMICA") == 0)
    {
        scanf("%s", opc1); // assento especial
        Economica *res = criaEconomica(malas, opc1);
        insereReservaNaFila(f, cpf, codVoo, res, getTipoEconomica, imprimeEconomica, desalocaEconomica, processaReserva);
    }
    else if (strcmp(tipoReserva, "EXECUTIVA") == 0)
    {
        scanf("%s %s", opc1, opc2); // refeicao especial, lounge
        tExecutiva *res = criaExecutiva(malas, opc1, opc2);
        insereReservaNaFila(f, cpf, codVoo, res, getTipoExecutiva, imprimeExecutiva, desalocaExecutiva, processaReserva);
    }
    else if (strcmp(tipoReserva, "PRIME") == 0)
    {
        scanf("%s %s", opc1, opc2); // tipo refeicao, motorista
        tPrime *res = criaPrime(malas, opc1, opc2);
        insereReservaNaFila(f, cpf, codVoo, res, getTipoPrime, imprimePrime, desalocaPrime, processaReserva);
    }
}

/* Realiza ação solicitada pelo usuário */
void realizaAcao(Fila *f, tListaPassageiro *lp, tListaTripulantes *lt, ListaAeronave *la, ListaVoo *lv)
{
    char acao[MAX_TAM_ACAO];

    scanf(" %[^\n]", acao); // lê a ação inteira após o 'E'

    if (strcmp(acao, "PASSAGEIROS") == 0)
    {
        notificaListaPassageiro(lp);
    }
    else if (strcmp(acao, "TRIPULANTES") == 0)
    {
        notificaListaTripulantes(lt);
    }
    else if (strcmp(acao, "RANKING PASSAGEIROS") == 0)
    {
        rankingPassageiro(lp);
    }
    else if (strcmp(acao, "RANKING TRIPULANTES") == 0)
    {
        rankingTripulantes(lt);
    }
    else if (strcmp(acao, "RELATORIO") == 0)
    {
        geraRelatorio(f, lt, lp, la, lv);
    }
    else if (strcmp(acao, "PROCESSA RESERVAS") == 0)
    {
        distribuiReservaFila(f, lt, lp, lv);
    }
    else if (strcmp(acao, "CONSULTA RESERVAS") == 0)
    {
        printf("================================\n");
        printf("===== Consulta Reservas ========\n");
        printf("================================\n");
        imprimeFila(f);
        printf("================================\n");
    }
}

/* Distribui reserva da fila entre os tripulantes e processa reservas */
void distribuiReservaFila(Fila *f, tListaTripulantes *lt, tListaPassageiro *lp, ListaVoo *lv)
{
    int total = getQntdReservaFila(f);

    for (int i = 0; i < total; i++)
    {
        Reserva *r = getReservaNaPosicaoFila(f, i);
        tPassageiro *p = buscaPassageiroCPF(lp, getCPFSolicitanteReserva(r));
        tVoo *v = buscaVooCodigo(lv, getCodigoVooReserva(r));

        if (p && v)
        {
            float precoBase = getPrecoVoo(v);
            float precoFinal = precoBase;
            float taxaBagagem = 0;

            char tipo = getTipoReserva(r);

            if (tipo == 'E')
            {
                taxaBagagem = getNumBagagensEconomica(getDadoReserva(r)) * 50;
            }
            else if (tipo == 'X')
            {
                precoBase *= 1.30;
                taxaBagagem = getNumBagagensExecutiva(getDadoReserva(r)) * 50;
            }
            else if (tipo == 'P')
            {
                precoBase *= 1.70;
                taxaBagagem = getNumBagagensPrime(getDadoReserva(r)) * 50;
            }

            /* Aplica desconto por fidelidade */
            char *fidelidade = getFidelidadePassageiro(p);
            if (strcmp(fidelidade, "PRATA") == 0)
            {
                precoBase *= 0.98;
            }
            else if (strcmp(fidelidade, "OURO") == 0)
            {
                precoBase *= 0.95;
            }
            precoFinal = precoBase + taxaBagagem;
            
            setPrecoReserva(r, precoFinal);
            setStatusReserva(r, "CONFIRMADA");

            AcrescentaReservaPassageiro(p);
        }
        else
        {
            setPrecoReserva(r, 0);
            setStatusReserva(r, "CANCELADA");
        }
    }
}

/* Gera relatório do sistema */
void geraRelatorio(Fila *f, tListaTripulantes *lt, tListaPassageiro *lp, ListaAeronave *la, ListaVoo *lv)
{

    distribuiReservaFila(f, lt, lp, lv);
    int totalReservas = getQntdReservaFila(f);
    int confirmadas = getQntdReservasConfirmadasFila(f);
   // int canceladas = totalReservas - confirmadas;

    printf("=============================\n");
    printf("========= RELATORIO =========\n");
    printf("=============================\n");
    printf("- Aeronaves: %d\n", getQtdAeronaves(la));
    printf("- Voos: %d\n", getQtdVoos(lv));
    printf("- Reservas: %d\n", totalReservas);
    printf("- Reservas confirmadas: %d\n", confirmadas);
    printf("- Passageiros: %d\n", getQtdPassageirosCadastrados(lp));
    printf("- Media de idade passageiros: %d\n", mediaIdadePassageiros(lp));
    printf("- Tripulantes: %d\n", getQtdTripulantesCadastrados(lt));
    printf("- Media de horas trabalhadas: %d\n", mediaHorasTripulantes(lt));
    printf("=============================\n");
}
