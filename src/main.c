#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>
#include <time.h>
#include "../include/cliente.h"
#include "../include/quarto.h"
#include "../include/historico.h"
#include "../include/reserva.h"
#include "../include/Espera.h"
#include "../include/menus.h"
#include "../include/Auxiliares/funcoesAuxiliares.h"

void salvarHistorico(PilhaHistorico *historico, const char *modulo, const char *operacao, const char *descricao) {

    if (!registrarOperacao(historico, modulo, operacao, descricao)) {
        printf("Aviso: nao foi possivel salvar o historico.\n");
    }
}

int disponibilidadeClientes(Cliente **clientes, int qtdClientes, int *capacidadeClientes) {

    if (clientes == NULL || capacidadeClientes == NULL || qtdClientes < 0 || *capacidadeClientes < 0 || (*clientes == NULL && *capacidadeClientes > 0)) {
        return 0;
    }

    if (qtdClientes >= *capacidadeClientes) {

        if (*capacidadeClientes > INT_MAX / 2) {
            return 0;
        }

        int capacidadeTemp = (*capacidadeClientes == 0) ? 1 : *capacidadeClientes * 2;

        if ((size_t)capacidadeTemp > SIZE_MAX / sizeof(Cliente)) {
            return 0;
        }

        Cliente *listaTemp = realloc(*clientes, capacidadeTemp * sizeof(Cliente));

        if (listaTemp == NULL) {
            printf("Houve um erro ao alocar memória para Clientes.\n");
            return 0;
        }

        *capacidadeClientes = capacidadeTemp;

        *clientes = listaTemp;

        return 1;
    }

    return 1;
}

void listarQuartosDisponiveis(Quarto *raiz) {
    if (raiz == NULL) {
        return;
    }

    listarQuartosDisponiveis(raiz->esq);

    if (raiz->Status == DISPONIVEL) {
        imprimirDadosQuarto(raiz);
    }

    listarQuartosDisponiveis(raiz->dir);
}

void liberarReservas(ListaReservas *reservas) {
    if (reservas == NULL) {
        return;
    }

    NoReserva *atual = reservas->primeiro;

    while (atual != NULL) {
        NoReserva *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
}

void liberarEspera(FilaEspera *fila) {
    Espera *atual;

    while ((atual = desenfilerar(fila)) != NULL) {
        free(atual);
    }
}

void liberarQuartos(Quarto *raiz) {
    if (raiz == NULL) {
        return;
    }

    liberarQuartos(raiz->esq);
    liberarQuartos(raiz->dir);
    free(raiz);
}



int main(void) {
    int capacidadeClientes = 100;
    int qtdClientes = 0;
    int proximoIdCliente = 100;

    Cliente *clientes = malloc(capacidadeClientes * sizeof(Cliente));

    if (clientes == NULL) {
        printf("Ocorreu um erro ao alocar memória para Clientes.\n");
        return 0;
    }

    Quarto *quartos = NULL;
    PilhaHistorico historico;
    ListaReservas reservas = {0};
    FilaEspera fila;
    int proximoIdReserva = 1;
    int proximoIdEspera = 1;
    int opcao;

    (void)proximoIdEspera;

    iniciarHistorico(&historico);

    if (!inicializarListaReservas(&reservas)) {
        free(clientes);
        return 1;
    }

    iniciarFila(&fila);

    srand(time(NULL));

    do {
        printf("\n========================================\n");
        printf("       HOSPEDA - SISTEMA DE HOTEL\n");
        printf("========================================\n");
        printf("\n1 - Gerenciar clientes\n");
        printf("2 - Gerenciar quartos\n");
        printf("3 - Gerenciar histórico\n");
        printf("4 - Gerenciar reservas\n");
        printf("5 - Algoritimos de ordenação\n");
        printf("0 - Encerrar programa\n");

        opcao = lerNumero("\nEscolha uma opção: ");

        switch (opcao) {
            case 1:
                limparTela();
                menuClientes(&clientes, &qtdClientes, &capacidadeClientes, &proximoIdCliente, &historico);
                break;

            case 2:
                limparTela();
                menuQuartos(&quartos, &historico);
                break;

            case 3:
                limparTela();
                menuHistorico(&historico);
                break;

            case 4:
                limparTela();
                menuReservas(&reservas, clientes, qtdClientes, quartos, &proximoIdReserva, &historico);
                break;

            case 5:
                limparTela();
                menuAlgoritmos(&clientes, &qtdClientes, &capacidadeClientes, &proximoIdCliente);
                break;

            case 0:
                limparTela();
                printf("Programa encerrado. Obrigado por utilizar o Hospeda!\n");
                break;  

            default:
                limparTela();
                printf("Opcao invalida. Tente novamente.\n");
                break;
        }
    } while (opcao != 0);

    liberarHistorico(&historico);
    liberarReservas(&reservas);
    liberarEspera(&fila);
    free(clientes);
    liberarQuartos(quartos);

    return 0;
}
