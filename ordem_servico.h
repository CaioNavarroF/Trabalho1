#ifndef ORDEM_SERVICO_H
#define ORDEM_SERVICO_H

#include <stddef.h>

#define TAM_PLACA_OS 8

/* Dados básicos de uma Ordem de Serviço. */
typedef struct OrdemServico {
    int id;
    int idCliente;
    char placaVeiculo[TAM_PLACA_OS];
} OrdemServico;

/* Nó da lista encadeada de Ordens de Serviço. */
typedef struct NoOrdemServico {
    OrdemServico dados;
    struct NoOrdemServico *proximo;
} NoOrdemServico;

/* Lista de Ordens de Serviço; inicio e fim permitem inserção no final em O(1). */
typedef struct ListaOrdensServico {
    NoOrdemServico *inicio;
    NoOrdemServico *fim;
    size_t quantidade;
} ListaOrdensServico;

/* Função chamada para cada OS encontrada/listada. */
typedef void (*OrdemServicoCallback)(const OrdemServico *os, void *contexto);

/* Inicializa a lista vazia.
   Parâmetros: lista — endereço da lista.
   Retorno: nenhum. */
void inicializarOrdensServico(ListaOrdensServico *lista);

/* Insere uma cópia da OS no final da lista.
   Parâmetros: lista — lista de destino; os — dados da OS a inserir.
   Retorno: 1 em caso de sucesso; 0 em caso de falha. */
int inserirOS(ListaOrdensServico *lista, const OrdemServico *os);

/* Procura uma OS pelo ID.
   Parâmetros: lista — lista pesquisada; id — identificador procurado.
   Retorno: ponteiro para a OS encontrada ou NULL se não existir. */
OrdemServico *buscarOS(ListaOrdensServico *lista, int id);

/* Chama callback para cada OS associada à placa informada.
   Parâmetros: lista — lista pesquisada; placa — placa do veículo;
               callback — função chamada para cada OS;
               contexto — dado adicional repassado ao callback.
   Retorno: quantidade de OS encontradas. */
size_t buscarOSPorVeiculo(const ListaOrdensServico *lista, const char *placa,
                          OrdemServicoCallback callback, void *contexto);

/* Chama callback para cada OS associada ao cliente informado.
   Parâmetros: lista — lista pesquisada; idCliente — ID do cliente;
               callback — função chamada para cada OS;
               contexto — dado adicional repassado ao callback.
   Retorno: quantidade de OS encontradas. */
size_t buscarOSPorCliente(const ListaOrdensServico *lista, int idCliente,
                          OrdemServicoCallback callback, void *contexto);

/* Remove uma OS pelo ID.
   Parâmetros: lista — lista de origem; id — identificador a remover.
   Retorno: 1 se removeu; 0 se não encontrou ou ocorreu falha. */
int excluirOS(ListaOrdensServico *lista, int id);

/* Atualiza os vínculos da OS com cliente e veículo.
   Parâmetros: lista — lista pesquisada; id — OS a alterar;
               novoIdCliente — novo ID do cliente;
               novaPlaca — nova placa do veículo.
   Retorno: 1 se atualizou; 0 se o ID não foi encontrado. */
int atualizarOS(ListaOrdensServico *lista, int id,
                int novoIdCliente, const char *novaPlaca);

/* Percorre a lista e chama callback para cada OS.
   Parâmetros: lista — lista consultada; callback — função para cada registro;
               contexto — dado adicional repassado ao callback.
   Retorno: quantidade de OS percorridas. */
size_t listarOS(const ListaOrdensServico *lista,
                OrdemServicoCallback callback, void *contexto);

/* Libera todos os nós da lista.
   Parâmetros: lista — lista a liberar.
   Retorno: nenhum. */
void destruirOrdensServico(ListaOrdensServico *lista);

#endif
