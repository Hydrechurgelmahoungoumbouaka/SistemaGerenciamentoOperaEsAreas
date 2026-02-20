#include "voo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Voo
{
    char codigo[TAM_CODIGO];
    char origem[TAM_CIDADE];
    char destino[TAM_CIDADE];

    tAeronave *aeronave;
    tData *data;

    int horaSaida;
    int horaChegada;
    float preco;
};

tVoo *criaVoo(char *codigo, char *origem, char *destino, tAeronave *aeronave, tData *data, int horaSaida, int horaChegada, float preco)
{
    tVoo *v = malloc(sizeof(tVoo));
    if (!v)
        return NULL;

    strcpy(v->codigo, codigo);
    strcpy(v->origem, origem);
    strcpy(v->destino, destino);

    v->aeronave = aeronave;
    v->data = data;
    v->horaSaida = horaSaida;
    v->horaChegada = horaChegada;
    v->preco = preco;

    /* aeronave passa a estar em uso */
    deslocaAeronave(aeronave);

    return v;
}

tVoo *leVoo(ListaAeronave *la)
{
    char codigo[TAM_CODIGO];
    char origem[TAM_CIDADE];
    char destino[TAM_CIDADE];
    char codigoAeronave[TAM_CODIGO];
    int horaSaida, horaChegada;
    float preco;
    tData *data;

    scanf("%[^\n]\n", codigo);
    scanf("%[^\n]\n", origem);
    scanf("%[^\n]\n", destino);
    scanf("%[^\n]\n", codigoAeronave);

    data = leData();
    scanf("%d\n", &horaSaida);
    scanf("%d\n", &horaChegada);
    scanf("%f\n", &preco);

    tAeronave *a = buscaAeronave(la, codigoAeronave);
    if (!a)
        return NULL;

    return criaVoo(codigo, origem, destino, a, data, horaSaida, horaChegada, preco);
}

void imprimeVoo(tVoo *v)
{
    tVoo *voto = (tVoo *)v;
    if (!voto)
        return;

    printf("- Codigo do Voo: %s\n", voto->codigo);
    printf("- Origem: %s\n", voto->origem);
    printf("- Destino: %s\n", voto->destino);
    printf("- Data do Nascimento: ");
    imprimeData(voto->data);
    printf("- Saida: %dh", voto->horaSaida);
    printf("- Chegada: %dh\n", voto->horaChegada);
    printf("- Preco: %.2f\n", voto->preco);

    if (voto->aeronave)
    {
        printf("- Aeronave: %s\n", getCodigoAeronave(voto->aeronave));
    }
}

char *getCodigoVoo(tVoo *v)
{
    tVoo *voto = (tVoo *)v;
    return (voto->codigo);
}

char *getOrigemVoo(tVoo *v)
{
    tVoo *voto = (tVoo *)v;
    return (voto->origem);
}

char *getDestinoVoo(tVoo *v)
{
    tVoo *voto = (tVoo *)v;
    return (voto->destino);
}

tAeronave *getAeronaveVoo(tVoo *v)
{
    tVoo *voto = (tVoo *)v;
    return (voto->aeronave);
}

tData *getDataVoo(tVoo *v)
{
    tVoo *voto = (tVoo *)v;
    return (voto->data);
}

int getHoraSaidaVoo(tVoo *v)
{
    tVoo *voto = (tVoo *)v;
    return (voto->horaSaida);
}

int getHoraChegadaVoo(tVoo *v)
{
    tVoo *voto = (tVoo *)v;
    return (voto->horaChegada);
}

float getPrecoVoo(tVoo *v)
{
    tVoo *voto = (tVoo *)v;
    return (voto->preco);
}

int conflitoHorarioVoo(tVoo *v, tVoo *outro)
{
    tVoo *voto = (tVoo *)v;
    if (!voto || !outro)
        return 0;

    if (!comparaData(voto->data, outro->data))
        return 0;

    if (voto->horaSaida < outro->horaChegada &&
        outro->horaSaida < voto->horaChegada)
        return 1;
    return 0;
}

void liberaVoo(tVoo *v)
{
    tVoo *voto = (tVoo *)v;
    if (v->data)
    {
        liberaData(getDataVoo(v));
    }
    free(voto);
}
