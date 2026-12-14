#include "ordem_servico.h"
#include <stdlib.h>
#include <string.h>
static int texto(const char *s, size_t max) { return s && *s && strlen(s)<max; }
static int placaValida(const char *s) { return texto(s,8) && strlen(s)==7; }

void inicializarOrdensServico(ListaOrdensServico *lista) {
    if(lista) { lista->inicio=NULL; lista->fim=NULL; lista->quantidade=0; }
}

OrdemServico *buscarOS(ListaOrdensServico *lista, int id) {
    if(!lista || !(id>0)) return NULL;
    for(NoOrdemServico *n=lista->inicio; n; n=n->proximo)
        if(n->dados.id==id) return &n->dados;
    return NULL;
}

int inserirOS(ListaOrdensServico *lista, const OrdemServico *d) {
    if(!lista || !d || !(d->id>0 && d->idCliente>0 && placaValida(d->placaVeiculo)) || buscarOS(lista,d->id)) return 0;
    NoOrdemServico *n=malloc(sizeof *n);
    if(!n) return 0;
    n->dados=*d; n->proximo=NULL;
    if(lista->fim) lista->fim->proximo=n;
    else lista->inicio=n;
    lista->fim=n; lista->quantidade++;
    return 1;
}

int excluirOS(ListaOrdensServico *lista, int id) {
    if(!lista || !(id>0)) return 0;
    NoOrdemServico *anterior=NULL, *n=lista->inicio;
    while(n && !(n->dados.id==id)) { anterior=n; n=n->proximo; }
    if(!n) return 0;
    if(anterior) anterior->proximo=n->proximo;
    else lista->inicio=n->proximo;
    if(lista->fim==n) lista->fim=anterior;
    free(n); lista->quantidade--;
    return 1;
}

int atualizarOS(ListaOrdensServico *lista, int id, int novoIdCliente, const char *novaPlaca) {
    OrdemServico *d=buscarOS(lista,id);
    if(!d) return 0;
    if(novoIdCliente<=0||!placaValida(novaPlaca)) return 0;
    d->idCliente=novoIdCliente; strcpy(d->placaVeiculo,novaPlaca);
    return 1;
}

size_t buscarOSPorVeiculo(const ListaOrdensServico *lista, const char * placa, OrdemServicoCallback callback, void *contexto) {
    if(!lista || !(placaValida(placa))) return 0;
    size_t total=0;
    for(const NoOrdemServico *n=lista->inicio; n; n=n->proximo) {
        if(strcmp(n->dados.placaVeiculo,placa)==0) { if(callback) callback(&n->dados,contexto); total++; }
    }
    return total;
}

size_t buscarOSPorCliente(const ListaOrdensServico *lista, int idCliente, OrdemServicoCallback callback, void *contexto) {
    if(!lista || !(idCliente>0)) return 0;
    size_t total=0;
    for(const NoOrdemServico *n=lista->inicio; n; n=n->proximo) {
        if(n->dados.idCliente==idCliente) { if(callback) callback(&n->dados,contexto); total++; }
    }
    return total;
}

size_t listarOS(const ListaOrdensServico *lista, OrdemServicoCallback callback, void *contexto) {
    if(!lista || !(1)) return 0;
    size_t total=0;
    for(const NoOrdemServico *n=lista->inicio; n; n=n->proximo) {
        if(1) { if(callback) callback(&n->dados,contexto); total++; }
    }
    return total;
}

void destruirOrdensServico(ListaOrdensServico *lista) {
    if(!lista) return;
    NoOrdemServico *n=lista->inicio;
    while(n) { NoOrdemServico *prox=n->proximo; free(n); n=prox; }
    inicializarOrdensServico(lista);
}
