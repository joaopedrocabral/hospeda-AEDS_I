#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdint.h>
#include <time.h>
#include "Entidades/quarto.h"
#include "Entidades/reserva.h"
#include "Auxiliares/Espera.h"
#include "Auxiliares/historico.h"
#include "Auxiliares/menus.h"
#include "Auxiliares/funcoesAuxiliares.h"

void salvarHistorico(PilhaHistorico *historico, const char *modulo, const char *operacao, const char *descricao) {

    if (!registrarOperacao(historico, modulo, operacao, descricao)) {
        printf("Aviso: nao foi possivel salvar o historico.\n");
    }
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

    srand(time(NULL));

    int capacidadeClientes = 100;
    int qtdClientes = 0;
    int proximoIdCliente = 1;

    Cliente *clientes = malloc(capacidadeClientes * sizeof(Cliente));

    if (clientes == NULL) {
        printf("Ocorreu um erro ao alocar memória para Clientes.\n");
        return 1;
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

        if (entradaFinalizada()) {
            break;
        }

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
    } while (opcao != 0 && !entradaFinalizada());

    liberarHistorico(&historico);
    liberarReservas(&reservas);
    liberarEspera(&fila);
    free(clientes);
    liberarQuartos(quartos);

    return 0;
}
