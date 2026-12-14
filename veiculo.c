#include "veiculo.h"
#include <stdlib.h>
#include <string.h>
static int texto(const char *s, size_t max) { return s && *s && strlen(s)<max; }
static int placaValida(const char *s) { return texto(s,8) && strlen(s)==7; }

void inicializarVeiculos(ListaVeiculos *lista) {
    if(lista) { lista->inicio=NULL; lista->fim=NULL; lista->quantidade=0; }
}

Veiculo *buscarVeiculo(ListaVeiculos *lista, const char * placa) {
    if(!lista || !(placaValida(placa))) return NULL;
    for(NoVeiculo *n=lista->inicio; n; n=n->proximo)
        if(strcmp(n->dados.placa,placa)==0) return &n->dados;
    return NULL;
}

int inserirVeiculo(ListaVeiculos *lista, const Veiculo *d) {
    if(!lista || !d || !(texto(d->modelo,21) && placaValida(d->placa) && d->ano>0 && d->idCliente>0) || buscarVeiculo(lista,d->placa)) return 0;
    NoVeiculo *n=malloc(sizeof *n);
    if(!n) return 0;
    n->dados=*d; n->proximo=NULL;
    if(lista->fim) lista->fim->proximo=n;
    else lista->inicio=n;
    lista->fim=n; lista->quantidade++;
    return 1;
}

int excluirVeiculo(ListaVeiculos *lista, const char * placa) {
    if(!lista || !(placaValida(placa))) return 0;
    NoVeiculo *anterior=NULL, *n=lista->inicio;
    while(n && !(strcmp(n->dados.placa,placa)==0)) { anterior=n; n=n->proximo; }
    if(!n) return 0;
    if(anterior) anterior->proximo=n->proximo;
    else lista->inicio=n->proximo;
    if(lista->fim==n) lista->fim=anterior;
    free(n); lista->quantidade--;
    return 1;
}

int atualizarVeiculo(ListaVeiculos *lista, const char * placa, const char *novoModelo, int novoAno, int novoIdCliente) {
    Veiculo *d=buscarVeiculo(lista,placa);
    if(!d) return 0;
    if(!texto(novoModelo,21)||novoAno<=0||novoIdCliente<=0) return 0;
    strcpy(d->modelo,novoModelo); d->ano=novoAno; d->idCliente=novoIdCliente;
    return 1;
}

size_t buscarVeiculoPorCliente(const ListaVeiculos *lista, int idCliente, VeiculoCallback callback, void *contexto) {
    if(!lista || !(idCliente>0)) return 0;
    size_t total=0;
    for(const NoVeiculo *n=lista->inicio; n; n=n->proximo) {
        if(n->dados.idCliente==idCliente) { if(callback) callback(&n->dados,contexto); total++; }
    }
    return total;
}

size_t listarVeiculos(const ListaVeiculos *lista, VeiculoCallback callback, void *contexto) {
    if(!lista || !(1)) return 0;
    size_t total=0;
    for(const NoVeiculo *n=lista->inicio; n; n=n->proximo) {
        if(1) { if(callback) callback(&n->dados,contexto); total++; }
    }
    return total;
}

void destruirVeiculos(ListaVeiculos *lista) {
    if(!lista) return;
    NoVeiculo *n=lista->inicio;
    while(n) { NoVeiculo *prox=n->proximo; free(n); n=prox; }
    inicializarVeiculos(lista);
}
