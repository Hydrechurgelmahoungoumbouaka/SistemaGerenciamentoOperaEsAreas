
#include "reserva.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
/**
 * Estrutura de uma Reserva contendo os parametros comuns entre todos os tipos de Reservas e um tipo genérico.
 */
struct Reserva
{
    void *dado;

    char *cpf;
    char *codigo;
    char *status;
    char *id;

    float preco;

    func_ptr_tipo ptr_tipo;
    func_ptr_desaloca ptr_desaloca;
    func_ptr_imprime ptr_imprime;
    func_ptr_processa ptr_processa;
};

/**
 * @brief Função de callback para imprimir uma reserva quando for solicitada uma consulta
 * @param dado um tipo genérico para representar os tipos de reservas.
 */
typedef void (*func_ptr_imprime)(void *dado);

/**
 * @brief Função de callback para desalocar da memória uma implementação especifica de reserva
 * @param dado um tipo genérico para representar os tipos de reservas.
 */
typedef void (*func_ptr_desaloca)(void *dado);

/*
 * @brief Função de callback para obter o tipo de uma reserva
 * @return caracter representando o tipo da reserva ('E' = Econômica, 'X' = Executiva, 'P' = Prime)
 */
typedef char (*func_ptr_tipo)();

/*
 * @brief Função de callback para processar uma reserva. Processar significa determinar se ela pode ser confirmada ou deve ser cancelada.
 * @param listaPassageiros Ponteiro para a lista de passageiros cadastrados
 * @param listaVoos Ponteiro para a lista de voos cadastrados
 * @param res Reserva a ser processada
 * @return 1 se a reserva for confirmada, 0 se for cancelada
 */
typedef int (*func_ptr_processa)(void *listaPassageiros, void *listaVoos, Reserva *res);

/**
 * @brief Aloca uma estrutura Reserva na memória e inicializa os parâmetro necessários
 * @param cpfPassageiro CPF do passageiro que está solicitando a reserva
 * @param codigoVoo Código do voo associado à reserva
 * @param dado   Uma reserva genérica  (considerando que existe mais de um tipo de reserva)
 * @param getTipo   Função de callback que retorna o tipo da reserva
 * @param imprime  Função de callback que irá imprimir uma reserva quando for solicitada uma consulta
 * @param desaloca  Função de callback que irá desalocar  uma reserva da memória
 * @param processa  Função de callback que irá processar uma reserva
 * @return  Uma estrutura Reserva inicializada.
 */
Reserva *criaReserva(char *cpfPassageiro, char *codigoVoo, void *dado, func_ptr_tipo getTipo,
                     func_ptr_imprime imprime, func_ptr_desaloca desaloca, func_ptr_processa processa)
{
    Reserva *res = (Reserva *)malloc(sizeof(Reserva));
    if (res == NULL)
    {
        printf("Erro ao alocar memoria para a reserva.\n");
        exit(1);
    }
    if (res != NULL)
    {
        res->cpf = strdup(cpfPassageiro);
        res->codigo = strdup(codigoVoo);

        res->dado = dado;

        res->ptr_tipo = getTipo;
        res->ptr_imprime = imprime;
        res->ptr_desaloca = desaloca;
        res->ptr_processa = processa;

        res->preco = 0;
        res->status = NULL;
        res->id = NULL;
        setStatusReserva(res, "SOLICITADA");
    }
    else
    {
        exit(1);
    }

    return res;
}

/**
 * @brief Compara o CPF de quem solicitou a abertura da reserva com um CPF informado
 * @param r Reserva inicializada
 * @param cpf CPF a ser comparado
 * @return 1 se os CPFs forem iguais, 0 caso contrário
 */
int comparaCPFSolicitanteReserva(Reserva *r, char *cpf)
{
    if (strcmp(r->cpf, cpf) == 0)
    {
        return 1;
    }
    return 0;
}

/**
 * @brief Processa uma reserva, verificando se os requisitos são atendidos e atualizando o status da reserva para CONFIRMADA ou CANCELADA
 * @param listaPassageiros Ponteiro para a lista de passageiros cadastrados
 * @param listaVoos Ponteiro para a lista de voos cadastrados
 * @param res Reserva a ser processada
 * @return 1 se a reserva for confirmada, 0 se for cancelada
 */
int processaReserva(void *listaPassageiros, void *listaVoos, Reserva *res)
{
    if (res == NULL || res->ptr_processa == NULL)
    {
        return 0;
    }
    int resultado = res->ptr_processa(listaPassageiros, listaVoos, res);

    if (resultado)
    {
        setStatusReserva(res, "CONFIRMADA");
    }
    else
    {
        setStatusReserva(res, "CANCELADA");
    }
    return resultado;
}

/**
 * @brief  Desaloca uma reserva da memória
 * @param doc estrutura do tipo Reserva que deve ser liberada da memória
 */
void desalocaReserva(Reserva *r)
{
    if (r != NULL)
    {
        if (r->ptr_desaloca != NULL && r->dado != NULL)
            r->ptr_desaloca(r->dado);

        free(r->codigo);
        free(r->cpf);
        free(r->status);
        free(r->id);
        free(r);
    }
}

/**
 * @brief  Imprime uma reserva
 * @param doc Reserva a ser notificada
 */
void imprimeReserva(Reserva *r)
{
    /*========== RESERVA ===========
- ID: Res-1
- Passageiro: 255.942.213-22
- Status: SOLICITADA
- Código do voo: SM3410
- Preco: 0.00
- Tipo: PRIME
- Numero de Bagagens: 2
- Refeicao: COMPLETA
- Motorista: NAO
===============================
*/
    if (r == NULL)
    {
        printf("Reserva invalida!\n");
        exit(1);
    }

    if (r != NULL)
    {
        printf("- ID: %s\n", r->id);
        printf("- Passageiro: %s\n", r->cpf);
        printf("- Status: %s\n", r->status);
        printf("- Codigo do Voo: %s\n", r->codigo);
        printf("- Preco: %.2f\n", r->preco);

        if (r->ptr_imprime != NULL)
        {
            r->ptr_imprime(r->dado);
        }
       printf("===============================\n");
    }
}

/**
 * @brief Atribui um preço a uma reserva
 * @param d Reserva inicializada
 * @param preco Preço a ser atribuido à reserva
 */
void setPrecoReserva(Reserva *d, float preco)
{
    d->preco = preco;
}

/**
 * @brief Atribui um status a uma reserva (CONFIRMADA, CANCELADA ou SOLICITADA)
 * @param d Reserva inicializada
 * @param status Status a ser atribuido à reserva
 */
void setStatusReserva(Reserva *d, char *status)
{
    if (d->status != NULL)
    {
        free(d->status);
    }
    d->status = strdup(status);
}

/**
 * @brief Atribui um ID a uma reserva
 * @param d Reserva inicializada
 * @param id ID a ser atribuido à reserva
 */
void setIDReserva(Reserva *d, char *id)
{
    if (d->id != NULL)
    {
        free(d->id);
    }
    d->id = strdup(id);
}

/**
 * @brief Obtem o código do voo associado a uma reserva
 * @param r Reserva inicializada
 * @return código do voo da Reserva
 */
char *getCodigoVooReserva(Reserva *r)
{
    return (r->codigo);
}

/**
 * @brief Obtem o tipo de uma reserva
 * @param r Reserva inicializada
 * @return tipo da Reserva
 */
char getTipoReserva(Reserva *r)
{
    return r->ptr_tipo();
}

/**
 * @brief Obtem o CPF de quem solicitou a abertura da reserva
 * @param r Reserva inicializada
 * @return CPF de quem solicitou a abertura da reserva
 */
char *getCPFSolicitanteReserva(Reserva *r)
{
    return (r->cpf);
}

/**
 * @brief Obtem o status de uma reserva
 * @param r Reserva inicializada
 * @return status da Reserva
 */
char *getStatusReserva(Reserva *r)
{
    return (r->status);
}

/**
 * @brief Obtem o dado genérico de uma reserva
 * @param r Reserva inicializada
 * @return dado genérico da Reserva
 */
void *getDadoReserva(Reserva *r)
{
    return r->dado;
}
