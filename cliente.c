#include "cliente.h"
#include <stdlib.h>
#include <string.h>
static int texto(const char *s, size_t max) { return s && *s && strlen(s)<max; }

void inicializarClientes(ListaClientes *lista) {
    if(lista) { lista->inicio=NULL; lista->fim=NULL; lista->quantidade=0; }
}

Cliente *buscarCliente(ListaClientes *lista, int id) {
    if(!lista || !(id>0)) return NULL;
    for(NoCliente *n=lista->inicio; n; n=n->proximo)
        if(n->dados.id==id) return &n->dados;
    return NULL;
}

int inserirCliente(ListaClientes *lista, const Cliente *d) {
    if(!lista || !d || !(d->id>0 && texto(d->nome,51) && texto(d->telefone,13)) || buscarCliente(lista,d->id)) return 0;
    NoCliente *n=malloc(sizeof *n);
    if(!n) return 0;
    n->dados=*d; n->proximo=NULL;
    if(lista->fim) lista->fim->proximo=n;
    else lista->inicio=n;
    lista->fim=n; lista->quantidade++;
    return 1;
}

int excluirCliente(ListaClientes *lista, int id) {
    if(!lista || !(id>0)) return 0;
    NoCliente *anterior=NULL, *n=lista->inicio;
    while(n && !(n->dados.id==id)) { anterior=n; n=n->proximo; }
    if(!n) return 0;
    if(anterior) anterior->proximo=n->proximo;
    else lista->inicio=n->proximo;
    if(lista->fim==n) lista->fim=anterior;
    free(n); lista->quantidade--;
    return 1;
}

int atualizarCliente(ListaClientes *lista, int id, const char *novoNome, const char *novoTelefone) {
    Cliente *d=buscarCliente(lista,id);
    if(!d) return 0;
    if(!texto(novoNome,51)||!texto(novoTelefone,13)) return 0;
    strcpy(d->nome,novoNome); strcpy(d->telefone,novoTelefone);
    return 1;
}

size_t listarClientes(const ListaClientes *lista, ClienteCallback callback, void *contexto) {
    if(!lista || !(1)) return 0;
    size_t total=0;
    for(const NoCliente *n=lista->inicio; n; n=n->proximo) {
        if(1) { if(callback) callback(&n->dados,contexto); total++; }
    }
    return total;
}

void destruirClientes(ListaClientes *lista) {
    if(!lista) return;
    NoCliente *n=lista->inicio;
    while(n) { NoCliente *prox=n->proximo; free(n); n=prox; }
    inicializarClientes(lista);
}
