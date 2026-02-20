#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#include "fila.h"
#include "reserva.h"

struct Fila
{
    Reserva **dados;
    int qtdReserva;
    int qtdMaxReserva;
    int proxId;
};

/**
 * @brief Cria uma fila de reservas vazia
 * @return Ponteiro para a fila criada
 */
Fila *criaFila()
{
    Fila *f = (Fila *)malloc(sizeof(Fila));
    if (f == NULL)
    {
        printf("Erro ao alocar memoria para a fila.\n");
        exit(1);
    }

    if (f != NULL)
    {
        f->qtdReserva = 0;
        f->proxId = 1; // Inicializa o contador de id com 1
        f->qtdMaxReserva = 10;

        f->dados = (Reserva **)malloc(sizeof(Reserva *) * f->qtdMaxReserva);
        if (f->dados == NULL)
        {
            printf("Erro ao alocar memoria para reserva.\n");
            exit(1);
        }
    }
    else
    {
        exit(1);
    }

    return f;
}

/**
 * @brief Insere uma nova reserva na fila e realiza todas as operações de memória necessárias
 * @param f Fila de reservas
 * @param cpfPassageiro CPF do passageiro que está solicitando a reserva
 * @param codigoVoo Código do voo associado à reserva
 * @param dado   Uma reserva genérica  (considerando que existe mais de um tipo de reserva)
 * @param getTipo   Função de callback que retorna o tipo da reserva
 * @param notifica  Função de callback que irá imprimir uma reserva quando for solicitada uma consulta
 * @param desaloca  Função de callback que irá desalocar  uma reserva da memória
 * @param processa  Função de callback que irá processar uma reserva
 */
void insereReservaNaFila(Fila *f, char *cpfPassageiro, char *codigoVoo, void *dado,
                         func_ptr_tipo getTipo,
                         func_ptr_imprime notifica,
                         func_ptr_desaloca desaloca,
                         func_ptr_processa processa)
{
    if (f->qtdReserva == f->qtdMaxReserva)
    {
        f->qtdMaxReserva *= 2;
        f->dados = (Reserva **)realloc(f->dados, sizeof(Reserva *) * f->qtdMaxReserva);
        if (f->dados == NULL)
        {
            printf("Erro ao realocar memoria para reserva na fila.\n");
            exit(1); 
        }
    }

    Reserva *r = criaReserva(cpfPassageiro, codigoVoo, dado, getTipo, notifica, desaloca, processa);

    // GERA ID DINÂMICO
    char buffer[20];
    sprintf(buffer, "RES-%d", f->proxId++);
    setIDReserva(r, buffer);

    f->dados[f->qtdReserva] = r;
    f->qtdReserva++;
}

/** * @brief Desaloca toda a memória associada à fila de reservas
 * @param f Fila de reservas a ser desalocada
 */
void desalocaFila(Fila *f)
{
    if (f != NULL)
    {

        for (int i = 0; i < f->qtdReserva; i++)
        {
            desalocaReserva(f->dados[i]);
        }
        free(f->dados);
        free(f);
    }
}

/**
 * @brief Processa todas as reservas na fila, atualizando todas as informações necessárias que a fila mantém
 * @param f Fila de reservas a ser processada
 * @param listaPassageiros Ponteiro para a lista de passageiros cadastrados
 * @param listaVoos Ponteiro para a lista de voos cadastrados
 */
void processaReservasNaFila(Fila *f, void *listaPassageiros, void *listaVoos)
{

    for (int i = 0; i < f->qtdReserva; i++)
    {
        processaReserva(listaPassageiros, listaVoos, f->dados[i]);
    }
}

/**
 * @brief Imprime todas as reservas na fila quando solicitado uma consulta
 * @param f Fila de reservas a ser impressa
 */
void imprimeFila(Fila *f)
{
    if (f == NULL)
    {
        printf("Reserva invalida!\n");
        exit(1);
    }
    for (int i = 0; i < f->qtdReserva; i++)
    {
        imprimeReserva(f->dados[i]);
    }
  
}

/**
 * @brief Obtém a quantidade de total de reservas na fila
 * @param f Fila de reservas
 * @return Quantidade de reservas na fila
 */
int getQntdReservaFila(Fila *f)
{
    return f->qtdReserva;
}

/**
 * @brief Obtém a quantidade de reservas confirmadas na fila
 * @param f Fila de reservas
 * @return Quantidade de reservas confirmadas na fila
 */
int getQntdReservasConfirmadasFila(Fila *f)
{
    int contador = 0;

    for (int i = 0; i < f->qtdReserva; i++)
    {
        if (strcmp(getStatusReserva(f->dados[i]), "CONFIRMADA") == 0)
        {
            contador++;
        }
    }
    return contador;
}

/**
 * @brief Obtém uma reserva na posição especificada da fila
 * @param f Fila de reservas
 * @param posicao Posição da reserva desejada
 * @return Ponteiro para a reserva na posição especificada, ou NULL se a posição for inválida
 */
Reserva *getReservaNaPosicaoFila(Fila *f, int posicao)
{
    if (f == NULL || posicao < 0 || posicao >= f->qtdReserva)
        return NULL;

    return f->dados[posicao];
}
