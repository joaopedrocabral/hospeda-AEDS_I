#ifndef ESPERA_H
#define ESPERA_H

typedef struct Espera{
    int IdSolicitacao;
    int IdCliente;
    int NumeroQuarto;
    char DataEntrada[11];
    char DataSaida[11];
    struct Espera *prox;

}Espera;

typedef struct{
    Espera *inicio;
    Espera *fim;
}FilaEspera;

void iniciarFila(FilaEspera *fila);

Espera *criarSolicitacao(int IdSolicitacao,int IdCliente, int NumeroQuarto, char DataEntrada[], char DataSaida[]);

void enfilerar(FilaEspera *fila, Espera *nova);

Espera *desenfilerar(FilaEspera *fila);

Espera *buscarSolicitacao(FilaEspera *fila,int IdSolicitacao);

void listarFila(FilaEspera *fila);

void imprimirSolicitacao(Espera *Solicitacao);

#endif