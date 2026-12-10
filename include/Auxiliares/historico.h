#ifndef HISTORICO_H
#define HISTORICO_H

#include <time.h>

typedef struct Registro {
    int id;
    char modulo[30];
    char operacao[30];
    char descricao[150];
    time_t dataHora;
    struct Registro *proximo;
} Registro;


typedef struct {
    Registro *topo;
    int proximoId;
} PilhaHistorico;

void iniciarHistorico(PilhaHistorico *pilha);

void salvarHistorico(PilhaHistorico *historico, const char *modulo, const char *operacao, const char *descricao);

int registrarOperacao(PilhaHistorico *pilha, const char *modulo, const char *operacao, const char *descricao);

void listarHistorico(const PilhaHistorico *pilha);

void buscarHistorico(const PilhaHistorico *pilha, int id);

int desempilharHistorico(PilhaHistorico *pilha);

int removerHistoricoPorId(PilhaHistorico *pilha, int id);

void liberarHistorico(PilhaHistorico *pilha);

#endif
