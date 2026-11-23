#ifndef VEICULO_H
#define VEICULO_H

#include <stddef.h>

#define TAM_MODELO_VEICULO 21
#define TAM_PLACA 8

/* Dados de um veículo. A placa comporta sete caracteres e '\0'. */
typedef struct Veiculo {
    char modelo[TAM_MODELO_VEICULO];
    char placa[TAM_PLACA];
    int ano;
    int idCliente; /* Chave estrangeira: cliente proprietário do veículo. */
} Veiculo;

/* Nó da lista encadeada de veículos. */
typedef struct NoVeiculo {
    Veiculo dados;
    struct NoVeiculo *proximo;
} NoVeiculo;

/* Lista de veículos; inicio e fim permitem inserção no final em O(1). */
typedef struct ListaVeiculos {
    NoVeiculo *inicio;
    NoVeiculo *fim;
    size_t quantidade;
} ListaVeiculos;

/* Função chamada para cada veículo encontrado/listado. */
typedef void (*VeiculoCallback)(const Veiculo *veiculo, void *contexto);

/* Inicializa a lista vazia.
   Parâmetros: lista — endereço da lista.
   Retorno: nenhum. */
void inicializarVeiculos(ListaVeiculos *lista);

/* Insere uma cópia do veículo no final da lista.
   Parâmetros: lista — lista de destino; veiculo — dados a inserir.
   Retorno: 1 em caso de sucesso; 0 em caso de falha. */
int inserirVeiculo(ListaVeiculos *lista, const Veiculo *veiculo);

/* Procura um veículo pela placa.
   Parâmetros: lista — lista pesquisada; placa — placa procurada.
   Retorno: ponteiro para o veículo encontrado ou NULL se não existir. */
Veiculo *buscarVeiculo(ListaVeiculos *lista, const char *placa);

/* Chama callback para cada veículo pertencente ao cliente informado.
   Parâmetros: lista — lista pesquisada; idCliente — ID do cliente;
               callback — função chamada para cada veículo;
               contexto — dado adicional repassado ao callback.
   Retorno: quantidade de veículos encontrados. */
size_t buscarVeiculoPorCliente(const ListaVeiculos *lista, int idCliente,
                               VeiculoCallback callback, void *contexto);

/* Remove um veículo pela placa.
   Parâmetros: lista — lista de origem; placa — placa a remover.
   Retorno: 1 se removeu; 0 se não encontrou ou ocorreu falha. */
int excluirVeiculo(ListaVeiculos *lista, const char *placa);

/* Atualiza modelo, ano e cliente associado ao veículo.
   Parâmetros: lista — lista pesquisada; placa — veículo a alterar;
               novoModelo — novo modelo; novoAno — novo ano;
               novoIdCliente — ID do cliente associado.
   Retorno: 1 se atualizou; 0 se a placa não foi encontrada. */
int atualizarVeiculo(ListaVeiculos *lista, const char *placa,
                     const char *novoModelo, int novoAno, int novoIdCliente);

/* Percorre a lista e chama callback para cada veículo.
   Parâmetros: lista — lista consultada; callback — função para cada registro;
               contexto — dado adicional repassado ao callback.
   Retorno: quantidade de veículos percorridos. */
size_t listarVeiculos(const ListaVeiculos *lista,
                      VeiculoCallback callback, void *contexto);

/* Libera todos os nós da lista.
   Parâmetros: lista — lista a liberar.
   Retorno: nenhum. */
void destruirVeiculos(ListaVeiculos *lista);

#endif
