#ifndef CLIENTE_H
#define CLIENTE_H

#include <stddef.h>

#define TAM_NOME_CLIENTE 51
#define TAM_TELEFONE 13

/* Dados de um cliente. Os tamanhos incluem o caractere final '\0'. */
typedef struct Cliente {
    int id;
    char nome[TAM_NOME_CLIENTE];
    char telefone[TAM_TELEFONE];
} Cliente;

/* Nó da lista encadeada de clientes. */
typedef struct NoCliente {
    Cliente dados;
    struct NoCliente *proximo;
} NoCliente;

/* Lista de clientes; inicio e fim permitem inserção no final em O(1). */
typedef struct ListaClientes {
    NoCliente *inicio;
    NoCliente *fim;
    size_t quantidade;
} ListaClientes;

/* Função chamada para cada cliente listado; contexto permite dados adicionais. */
typedef void (*ClienteCallback)(const Cliente *cliente, void *contexto);

/* Inicializa a lista vazia.
   Parâmetros: lista — endereço da lista.
   Retorno: nenhum. */
void inicializarClientes(ListaClientes *lista);

/* Insere uma cópia do cliente no final da lista.
   Parâmetros: lista — lista de destino; cliente — dados a inserir.
   Retorno: 1 em caso de sucesso; 0 em caso de falha. */
int inserirCliente(ListaClientes *lista, const Cliente *cliente);

/* Procura um cliente pelo ID.
   Parâmetros: lista — lista pesquisada; id — identificador procurado.
   Retorno: ponteiro para o cliente encontrado ou NULL se não existir. */
Cliente *buscarCliente(ListaClientes *lista, int id);

/* Remove um cliente pelo ID.
   Parâmetros: lista — lista de origem; id — identificador a remover.
   Retorno: 1 se removeu; 0 se não encontrou ou ocorreu falha. */
int excluirCliente(ListaClientes *lista, int id);

/* Atualiza nome e telefone de um cliente.
   Parâmetros: lista — lista pesquisada; id — cliente a alterar;
               novoNome — novo nome; novoTelefone — novo telefone.
   Retorno: 1 se atualizou; 0 se o ID não foi encontrado. */
int atualizarCliente(ListaClientes *lista, int id,
                     const char *novoNome, const char *novoTelefone);

/* Percorre a lista e chama callback para cada cliente.
   Parâmetros: lista — lista consultada; callback — função para cada registro;
               contexto — dado adicional repassado ao callback.
   Retorno: quantidade de clientes percorridos. */
size_t listarClientes(const ListaClientes *lista,
                      ClienteCallback callback, void *contexto);

/* Libera todos os nós da lista.
   Parâmetros: lista — lista a liberar.
   Retorno: nenhum. */
void destruirClientes(ListaClientes *lista);

#endif
