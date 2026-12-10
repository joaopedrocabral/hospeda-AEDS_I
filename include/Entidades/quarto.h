#ifndef QUARTO_H
#define QUARTO_H

typedef enum { STANDARD, DELUXE, PREMIUM } TipoQuarto;

typedef enum { DISPONIVEL, RESERVADO, OCUPADO } StatusQuarto;

typedef struct Quarto {
    int Numero;
    int Andar;
    TipoQuarto Tipo;
    int Capacidade;
    float Diaria;
    StatusQuarto Status;
    struct Quarto *esq;
    struct Quarto *dir;
} Quarto;

void listarQuartosDisponiveis(Quarto *raiz);

Quarto *criarQuarto(int Numero, TipoQuarto Tipo, int Capacidade, float Diaria, StatusQuarto Status);

Quarto *inserirQuartos(Quarto *raiz, Quarto *novo);

Quarto *buscarQuartoNumero(Quarto *raiz, int Numero);

void listarQuartos(Quarto *raiz);

void imprimirDadosQuarto(Quarto *quarto);

Quarto *removerQuartos(Quarto *raiz, int Numero);

Quarto *menorQuarto(Quarto *raiz);

int obterAndar(int Numero);

#endif
