#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include "../include/quarto.h"

const char *tipoToString(TipoQuarto tipo) {
    switch (tipo) {
        case STANDARD:
            return "Standard";
        case DELUXE:
            return "Deluxe";
        case PREMIUM:
            return "Premium";
        default:
            return "Desconhecido";
    }
}

const char *statusToString(StatusQuarto status) {
    switch (status) {
        case DISPONIVEL:
            return "Disponível";
        case RESERVADO:
            return "Reservado";
        case OCUPADO:
            return "Ocupado";
        default:
            return "Desconhecido";
    }
}

int obterAndar(int Numero) {
    return Numero / 100;
}

Quarto *criarQuarto(int Numero, TipoQuarto Tipo, int Capacidade, float Diaria, StatusQuarto Status) {

    Quarto *novo = malloc(sizeof(Quarto));

    if (novo == NULL) {
        return NULL;
    }

    novo->Numero = Numero;
    novo->Andar = obterAndar(Numero);

    novo->Tipo = Tipo;
    novo->Capacidade = Capacidade;

    novo->Diaria = Diaria;

    novo->Status = Status;

    novo->esq = NULL;
    novo->dir = NULL;

    return novo;
}

void imprimirDadosQuarto(Quarto *quarto) {

    if (quarto == NULL) {
        return;
    }
    printf("Número: %d\n", quarto->Numero);
    printf("Andar: %d\n", quarto->Andar);
    printf("Tipo: %s\n", tipoToString(quarto->Tipo));
    printf("Capacidade: %d\n", quarto->Capacidade);
    printf("Diária: R$ %.2f\n", quarto->Diaria);
    printf("Status: %s\n", statusToString(quarto->Status));
}


Quarto *inserirQuartos(Quarto *raiz, Quarto *novo) {
    if (raiz == NULL) {
        return novo;
    }

    if (novo->Numero < raiz->Numero) {

        raiz->esq = inserirQuartos(raiz->esq, novo);

    } else if (novo->Numero > raiz->Numero) {

        raiz->dir = inserirQuartos(raiz->dir, novo);

    } else {

        printf("Já existe um quarto com o número %d.\n", novo->Numero);
        free(novo);
    }

    return raiz;
}

Quarto *menorQuarto(Quarto *raiz) {

    while (raiz != NULL && raiz->esq != NULL) {
        raiz = raiz->esq;
    }

    return raiz;
}

static Quarto *removerQuartosInterno(Quarto *raiz, int Numero, int validarStatus) {
    if (raiz == NULL) {
        return NULL;
    }

    if (Numero < raiz->Numero) {

        raiz->esq = removerQuartosInterno(raiz->esq, Numero, validarStatus);

    } else if (Numero > raiz->Numero) {

        raiz->dir = removerQuartosInterno(raiz->dir, Numero, validarStatus);

    } else {

        if (validarStatus && raiz->Status != DISPONIVEL) {

            printf("\nNão foi possivel remover Quarto %d.\n", Numero);

            return raiz;
        }

        if (raiz->esq == NULL && raiz->dir == NULL) {

            free(raiz);
            return NULL;
        }

        if (raiz->esq == NULL) {
        
            Quarto *temp = raiz->dir;

            free(raiz);
            return temp;
        }

        if (raiz->dir == NULL) {
            Quarto *temp = raiz->esq;
            free(raiz);
            return temp;
        }

        Quarto *temp = menorQuarto(raiz->dir);

        raiz->Numero = temp->Numero;
        raiz->Andar = temp->Andar;
        raiz->Tipo = temp->Tipo;
        raiz->Capacidade = temp->Capacidade;
        raiz->Diaria = temp->Diaria;
        raiz->Status = temp->Status;

        raiz->dir = removerQuartosInterno(raiz->dir, temp->Numero, 0);
    }

    return raiz;
}

Quarto *removerQuartos(Quarto *raiz, int Numero) {
    return removerQuartosInterno(raiz, Numero, 1);
}

Quarto *buscarQuartoNumero(Quarto *raiz, int Numero) {
    if (raiz == NULL) {
        return NULL;
    }

    if (raiz->Numero == Numero) {
        return raiz;
    }

    if (Numero < raiz->Numero) {
        return buscarQuartoNumero(raiz->esq, Numero);
    }

    if (Numero > raiz->Numero) {
        return buscarQuartoNumero(raiz->dir, Numero);
    }

    return NULL;
}

void listarQuartos(Quarto *raiz) {
    if (raiz == NULL) {
        return;
    }

    listarQuartos(raiz->esq);

    imprimirDadosQuarto(raiz);

    printf("\n=====================\n");

    listarQuartos(raiz->dir);
}