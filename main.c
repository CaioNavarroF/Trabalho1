#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "cliente.h"
#include "veiculo.h"
#include "ordem_servico.h"
static int ler(const char *msg,char *s,size_t tam){
    char buf[256]; printf("%s",msg); if(!fgets(buf,sizeof buf,stdin)) return 0;
    size_t n=strcspn(buf,"\n"); if(buf[n]!='\n'&&!feof(stdin)){int ch; while((ch=getchar())!='\n'&&ch!=EOF){} return 0;}
    if(n==0||n>=tam) return 0;
    buf[n]=0; strcpy(s,buf); return 1;
}
static int numero(const char *msg,int *v){char s[40],*fim; if(!ler(msg,s,sizeof s)) return 0; long n=strtol(s,&fim,10); if(*fim||n<0||n>INT_MAX) return 0; *v=(int)n; return 1;}
static void pc(const Cliente *d,void *ctx){(void)ctx; if(d) printf("Cliente %d: %s - %s\n",d->id,d->nome,d->telefone); else puts("Nao encontrado.");}
static void pv(const Veiculo *d,void *ctx){(void)ctx; if(d) printf("%s: %s, %d, cliente %d\n",d->placa,d->modelo,d->ano,d->idCliente); else puts("Nao encontrado.");}
static void po(const OrdemServico *d,void *ctx){(void)ctx; if(d) printf("OS %d: cliente %d, placa %s\n",d->id,d->idCliente,d->placaVeiculo); else puts("Nao encontrado.");}
int main(void){
 ListaClientes c; ListaVeiculos v; ListaOrdensServico o;
 inicializarClientes(&c); inicializarVeiculos(&v); inicializarOrdensServico(&o);
 int op; while(1){
 puts("\nOFICINA\n1 Cadastrar cliente | 2 Buscar | 3 Atualizar | 4 Excluir | 5 Listar clientes\n6 Cadastrar veiculo | 7 Buscar | 8 Atualizar | 9 Excluir | 10 Listar veiculos\n11 Abrir OS | 12 Buscar | 13 Atualizar | 14 Excluir | 15 Listar OS\n16 Veiculos por cliente | 17 OS por veiculo | 18 OS por cliente | 0 Sair");
 if(!numero("Opcao: ",&op)){if(feof(stdin)) break; puts("Entrada invalida.");continue;} if(!op) break;
 Cliente a={0}; Veiculo b={0}; OrdemServico d={0}; int ok=0; Veiculo *p;
 switch(op){
 case 1: case 3: if(numero("ID: ",&a.id)&&ler("Nome: ",a.nome,sizeof a.nome)&&ler("Telefone: ",a.telefone,sizeof a.telefone)) ok=op==1?inserirCliente(&c,&a):atualizarCliente(&c,a.id,a.nome,a.telefone); break;
 case 2: if(numero("ID: ",&a.id)){pc(buscarCliente(&c,a.id),NULL);continue;} break;
 case 4: if(numero("ID: ",&a.id)&&!buscarVeiculoPorCliente(&v,a.id,NULL,NULL)&&!buscarOSPorCliente(&o,a.id,NULL,NULL)) ok=excluirCliente(&c,a.id); break;
 case 5: ok=listarClientes(&c,pc,NULL)>0; break;
 case 6: case 8: if(ler("Placa: ",b.placa,sizeof b.placa)&&ler("Modelo: ",b.modelo,sizeof b.modelo)&&numero("Ano: ",&b.ano)&&numero("ID cliente: ",&b.idCliente)&&buscarCliente(&c,b.idCliente)) ok=op==6?inserirVeiculo(&v,&b):atualizarVeiculo(&v,b.placa,b.modelo,b.ano,b.idCliente); break;
 case 7: if(ler("Placa: ",b.placa,sizeof b.placa)){pv(buscarVeiculo(&v,b.placa),NULL);continue;} break;
 case 9: if(ler("Placa: ",b.placa,sizeof b.placa)&&!buscarOSPorVeiculo(&o,b.placa,NULL,NULL)) ok=excluirVeiculo(&v,b.placa); break;
 case 10: ok=listarVeiculos(&v,pv,NULL)>0; break;
 case 11: case 13: if(numero("ID OS: ",&d.id)&&numero("ID cliente: ",&d.idCliente)&&ler("Placa: ",d.placaVeiculo,sizeof d.placaVeiculo)&&buscarCliente(&c,d.idCliente)&&(p=buscarVeiculo(&v,d.placaVeiculo))&&p->idCliente==d.idCliente) ok=op==11?inserirOS(&o,&d):atualizarOS(&o,d.id,d.idCliente,d.placaVeiculo); break;
 case 12: if(numero("ID OS: ",&d.id)){po(buscarOS(&o,d.id),NULL);continue;} break;
 case 14: if(numero("ID OS: ",&d.id)) ok=excluirOS(&o,d.id); break;
 case 15: ok=listarOS(&o,po,NULL)>0; break;
 case 16: if(numero("ID cliente: ",&a.id)) ok=buscarVeiculoPorCliente(&v,a.id,pv,NULL)>0; break;
 case 17: if(ler("Placa: ",b.placa,sizeof b.placa)) ok=buscarOSPorVeiculo(&o,b.placa,po,NULL)>0; break;
 case 18: if(numero("ID cliente: ",&a.id)) ok=buscarOSPorCliente(&o,a.id,po,NULL)>0; break;
 }
 puts(ok?"Operacao concluida.":"Sem resultado ou falha: dados invalidos, duplicidade, vinculo existente ou falta de memoria.");
 }
 destruirOrdensServico(&o); destruirVeiculos(&v); destruirClientes(&c); return 0;
}
