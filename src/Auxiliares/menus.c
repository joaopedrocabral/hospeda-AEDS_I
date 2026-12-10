#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>
#include <time.h>
#include "../include/Auxiliares/menus.h"
#include "../include/Auxiliares/funcoesAuxiliares.h"
#include "../include/Entidades/cliente.h"
#include "../include/Algoritmos/ordenacao.h"

typedef void (*AlgoritmoOrdenacao)(
    Cliente *,
    int,
    EstatisticasOrdenacao *
);

static void executarTesteOrdenacao (Cliente *clientes, int qtdClientes, const char *nomeAlgoritmo, AlgoritmoOrdenacao algoritmo) {
    if (clientes == NULL || qtdClientes <= 0) {
        printf("Não existem clientes para realizar o teste.\n");
        return;
    }

    Cliente *copiaClientes = malloc(qtdClientes * sizeof(Cliente));

    if (copiaClientes == NULL) {
        printf("Erro ao alocar memória para realizar o teste.\n");
        return;
    }

    memcpy(copiaClientes, clientes, qtdClientes * sizeof(Cliente));

    EstatisticasOrdenacao estatisticas = {0, 0};

    clock_t inicio = clock();

    algoritmo(copiaClientes, qtdClientes, &estatisticas);

    clock_t fim = clock();

    double tempoExecucao = (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("\n========== RESULTADO DO %s ==========\n", nomeAlgoritmo);

    printf("Quantidade de clientes: %d\n", qtdClientes);
    printf("Comparações: %llu\n", estatisticas.comparacoes);
    printf("Trocas: %llu\n", estatisticas.trocas);
    printf("Tempo de execução: %.6f segundos\n", tempoExecucao);

    int opcaoExibir;

    do {
        printf("\nDeseja exibir a lista ordenada?\n");
        printf("1 - Sim\n");
        printf("2 - Não\n");
        printf("Opção: ");
        scanf("%d", &opcaoExibir);

        if (opcaoExibir != 1 && opcaoExibir != 2) {
            printf("Opção inválida! Tente novamente.\n");
        }

    } while (opcaoExibir != 1 && opcaoExibir != 2);

    if (opcaoExibir == 1) {
        int quantidadeExibir;

        printf("\nDigite a quantidade de clientes que deseja exibir (0 para todos): ");
        scanf("%d", &quantidadeExibir);

        if (quantidadeExibir < 0) {
            printf("Quantidade inválida!\n");

        } else {
            listarClientesQuantidade(copiaClientes, qtdClientes, quantidadeExibir);
        }
    }

    free(copiaClientes);
}

void submenuBuscarClientes(Cliente *clientes, int qtdClientes) {
    int opcao;

    do {
        printf("\n========== BUSCAR CLIENTE ==========\n");
        printf("1 - Buscar por ID\n");
        printf("2 - Buscar por Nome\n");
        printf("3 - Buscar por CPF\n");
        printf("0 - Voltar ao menu de clientes\n");

        opcao = lerNumero("\nEscolha uma opção: ");

        switch (opcao) {
            case 1: {
                int idCliente = lerNumero("\nDigite o ID do cliente: ");

                int indiceCliente = buscarClienteId(clientes, qtdClientes, idCliente);

                limparTela();

                if (indiceCliente == -1) {
                    printf("Cliente não encontrado.\n");
                    break;
                }

                printf("\nCliente localizado:\n\n");
                imprimirDadosCliente(&clientes[indiceCliente]);

                break;
            }

            case 2: {
                char nome[100];

                lerTexto("\nNome completo: ", nome, sizeof(nome));

                int indiceCliente = buscarClienteNome(clientes, qtdClientes, nome);

                limparTela();

                if (indiceCliente == -1) {
                    printf("Cliente não encontrado!\n");
                    break;
                }

                printf("\nCliente localizado:\n\n");
                imprimirDadosCliente(&clientes[indiceCliente]);

                break;
            }

            case 3: {
                char cpf[20];

                lerTexto("\nCPF (somente números): ", cpf, sizeof(cpf));

                int indiceCliente = buscarClienteCpf(clientes, qtdClientes, cpf);

                limparTela();

                if (indiceCliente == -1) {
                    printf("Cliente não encontrado!\n");
                    break;
                }

                printf("\nCliente localizado:\n\n");
                imprimirDadosCliente(&clientes[indiceCliente]);

                break;
            }

            case 0: {
                limparTela();
                break;
            }

            default: {
                limparTela();
                printf("Opção inválida. Tente novamente.\n");
            }
        }

    } while (opcao != 0);
}

void menuClientes(Cliente **clientes, int *qtdClientes, int *capacidadeClientes, int *proximoIdCliente, PilhaHistorico *historico) {
    int opcao;
    char nome[100];
    char cpf[20];
    char telefone[20];

    do {
        printf("\n========== MENU DE CLIENTES ==========\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Buscar cliente\n");
        printf("3 - Listar clientes\n");
        printf("4 - Remover cliente\n");
        printf("0 - Voltar ao menu principal\n");

        opcao = lerNumero("\nEscolha uma opção: ");

        switch (opcao) {
            case 1: {

                if (!disponibilidadeClientes(clientes, *qtdClientes, capacidadeClientes)) {
                    printf("Não é possível cadastrar novos clientes.\n");
                    break;
                }

                lerTexto("\nNome completo: ", nome, sizeof(nome));

                lerTexto("\nCPF (somente números): ", cpf, sizeof(cpf));

                lerTexto("\nTelefone (somente números): ", telefone, sizeof(telefone));

                limparTela();

                if (inserirCliente(*clientes, qtdClientes, *proximoIdCliente, nome, cpf, telefone)) {
                    char descricao[150];

                    snprintf(descricao, sizeof(descricao), "Cliente %d cadastrado: %s", *proximoIdCliente, (*clientes)[*qtdClientes - 1].nome);

                    salvarHistorico(historico, "Clientes", "Cadastro", descricao);

                    printf("\nCliente cadastrado com sucesso.\n");

                    (*proximoIdCliente)++;

                } else {
                    printf("\nNão foi possível cadastrar o cliente.\n");
                    break;
                }

                break;
            }

            case 2: {
                limparTela();

                if (*qtdClientes == 0) {
                    printf("Nenhum cliente cadastrado.\n");

                } else {
                    submenuBuscarClientes(*clientes, *qtdClientes);
                }
                break;
            }

            case 3: {
                limparTela();

                if (*qtdClientes == 0) {
                    printf("Nenhum cliente cadastrado.\n");

                } else {
                    printf("Clientes cadastrados: %d\n\n", *qtdClientes);
                    listarClientes(*clientes, *qtdClientes);
                }
                break;
            }

            case 4: {
                if (*qtdClientes == 0) {
                    limparTela();
                    printf("Nenhum cliente cadastrado.\n");
                    break;
                }

                int idCliente = lerNumero("ID do cliente que deseja remover: ");

                int indiceCliente = buscarClienteId(*clientes, *qtdClientes, idCliente);

                limparTela();

                if (indiceCliente == -1) {
                    printf("Cliente não encontrado.\n");
                    break;
                }

                printf("\nDeseja realmente remover o cliente %d - %s?\n", idCliente, (*clientes)[indiceCliente].nome);

                int opcao;

                do {
                    printf("\n1 - Confirmar\n");
                    printf("2 - Cancelar\n");

                    opcao = lerNumero("\nEscolha uma opção: ");

                    limparTela();

                    switch (opcao){
                        case 1: {
                            char descricao[150];

                            snprintf(descricao, sizeof(descricao), "Cliente %d removido: %s", idCliente, (*clientes)[indiceCliente].nome);

                            if (removerCliente(*clientes, qtdClientes, idCliente)) {
                                salvarHistorico(historico, "Clientes", "Remoção", descricao);
                                printf("Cliente removido com sucesso.\n");
                            }
                            break;
                        }

                        case 2:
                            printf("Operação cancelada. Retornando ao menu clientes.\n");
                            break;

                        default:
                            printf("Opção inválida. Tente novamente.\n");
                            break;
                    }
                } while (opcao != 1 && opcao != 2);

                break;
            }

            case 0:
                limparTela();
                printf("Voltando ao menu principal...\n");
                break;

            default:
                limparTela();
                printf("Opção inválida. Tente novamente.\n");
                break;
        }

    } while (opcao != 0);
}

void menuQuartos(Quarto **raiz, PilhaHistorico *historico) {
    int opcao;

    do {
        printf("\n========== MENU DE QUARTOS ==========\n");
        printf("1 - Cadastrar quarto\n");
        printf("2 - Buscar quarto\n");
        printf("3 - Listar quartos\n");
        printf("4 - Remover quarto\n");
        printf("5 - Listar quartos disponíveis\n");
        printf("0 - Voltar ao menu principal\n");

        opcao = lerNumero("Opção: ");

        if (opcao == 1) {
            int numero = lerNumero("Número do quarto: ");

            if (numero <= 0 || buscarQuartoNumero(*raiz, numero) != NULL) {
                printf("Número inválido ou quarto já cadastrado.\n");
                continue;
            }

            int tipo = lerNumero("Tipo (1 - Standard, 2 - Deluxe, 3 - Premium): ");
            int capacidade = lerNumero("Capacidade: ");
            char linha[80];
            float diaria;

            lerTexto("Valor da diária (ex.: 150.00): ", linha, sizeof(linha));

            if (tipo < 1 || tipo > 3 || capacidade <= 0 || sscanf(linha, "%f", &diaria) != 1 || diaria <= 0) {
                printf("Dados inválidos.\n");
                continue;
            }

            Quarto *novo = criarQuarto(numero, (TipoQuarto)(tipo - 1), capacidade, diaria, DISPONIVEL);

            if (novo == NULL) {
                printf("Erro de memória.\n");
                continue;
            }

            *raiz = inserirQuartos(*raiz, novo);

            if (buscarQuartoNumero(*raiz, numero) != NULL) {
                char descricao[150];

                snprintf(descricao, sizeof(descricao), "Quarto %d cadastrado", numero);

                salvarHistorico(historico, "Quartos", "Cadastro", descricao);

                printf("Quarto cadastrado com sucesso.\n");
            }

        } else if (opcao == 2) {
            int numero = lerNumero("Número do quarto: ");
            Quarto *quarto = buscarQuartoNumero(*raiz, numero);

            if (quarto != NULL) {
                imprimirDadosQuarto(quarto);

            } else {
                printf("Quarto não encontrado.\n");
            }

        } else if (opcao == 3) {
            if (*raiz == NULL) {
                printf("Nenhum quarto cadastrado.\n");

            } else {
                listarQuartos(*raiz);
            }

        } else if (opcao == 4) {
            int numero = lerNumero("Número do quarto: ");
            Quarto *quarto = buscarQuartoNumero(*raiz, numero);

            if (quarto == NULL) {
                printf("Quarto não encontrado.\n");
                continue;
            }

            if (quarto->Status != DISPONIVEL) {
                printf("Somente quartos disponíveis podem ser removidos.\n");
                continue;
            }

            if (lerNumero("Confirmar remoção? 1 - Sim, 2 - Não: ") != 1) {
                continue;
            }

            *raiz = removerQuartos(*raiz, numero);

            if (buscarQuartoNumero(*raiz, numero) == NULL) {
                char descricao[150];

                snprintf(descricao, sizeof(descricao), "Quarto %d removido", numero);
                salvarHistorico(historico, "Quartos", "Remoção", descricao);
                printf("Quarto removido com sucesso.\n");
            }

        } else if (opcao == 5) {
            listarQuartosDisponiveis(*raiz);

        } else if (opcao != 0) {
            printf("Opção inválida.\n");
        }

    } while (opcao != 0);
}

void menuReservas(ListaReservas *reservas, Cliente *clientes, int qtdClientes, Quarto *quartos, int *proximoId, PilhaHistorico *historico) {
    int opcao;

    do {
        printf("\n========== MENU DE RESERVAS ==========\n");
        printf("1 - Criar reserva\n");
        printf("2 - Buscar reserva por ID\n");
        printf("3 - Listar reservas\n");
        printf("4 - Cancelar reserva\n");
        printf("5 - Realizar check-in\n");
        printf("6 - Realizar check-out\n");
        printf("7 - Listar reservas por cliente\n");
        printf("0 - Voltar ao menu principal\n");

        opcao = lerNumero("Opção: ");

        if (opcao == 1) {
            int cliente = lerNumero("ID do cliente: ");
            int quarto = lerNumero("Número do quarto: ");
            char entrada[20];
            char saida[20];
            char descricao[150];

            lerTexto("Check-in (dd/mm/aaaa): ", entrada, sizeof(entrada));
            lerTexto("Check-out previsto (dd/mm/aaaa): ", saida, sizeof(saida));

            if (!validarDatasReserva(entrada, saida)) {
                printf("Datas inválidas.\n");
                continue;
            }

            if (criarReserva(reservas, clientes, qtdClientes, quartos, *proximoId, cliente, quarto, entrada, saida)) {
                snprintf(descricao, sizeof(descricao), "Reserva %d criada para cliente %d, quarto %d", *proximoId, cliente, quarto);

                salvarHistorico(historico, "Reservas", "Cadastro", descricao);

                (*proximoId)++;
            }

        } else if (opcao == 2) {
            NoReserva *r = buscarReservaId(reservas, lerNumero("ID: "));

            if (r != NULL) {
                imprimirDadosReserva(&r->dados, clientes, qtdClientes);

            } else {
                printf("Reserva não encontrada.\n");
            }

        } else if (opcao == 3) {
            listarReservas(reservas, clientes, qtdClientes);

        } else if (opcao == 7) {
            int idCliente = lerNumero("ID do cliente: ");
            listarReservasCliente(reservas, clientes, qtdClientes, idCliente);

        } else if (opcao >= 4 && opcao <= 6) {
            int id = lerNumero("ID da reserva: ");
            int sucesso = 0;
            const char *acao = opcao == 4 ? "Cancelamento" : opcao == 5 ? "Check-in" : "Check-out";

            if (opcao == 4) {
                sucesso = cancelarReserva(reservas, id, quartos);
            }

            if (opcao == 5) {
                sucesso = realizarCheckIn(reservas, id, quartos);
            }

            if (opcao == 6) {
                char data[20];

                lerTexto("Data de check-out (dd/mm/aaaa): ", data, sizeof(data));

                if (strlen(data) == 10) {
                    sucesso = realizarCheckOut(reservas, id, data, quartos);
                } else {
                    printf("Data inválida.\n");
                }
            }

            if (sucesso) {
                char descricao[150];

                snprintf(descricao, sizeof(descricao), "Reserva %d: %s", id, acao);

                salvarHistorico(historico, "Reservas", acao, descricao);

                printf("Operação realizada com sucesso.\n");
            }

        } else if (opcao != 0) {
            printf("Opção inválida.\n");
        }
    } while (opcao != 0);
}

void menuEspera(FilaEspera *fila, Cliente *clientes, int qtdClientes, Quarto *quartos, int *proximoId, PilhaHistorico *historico) {
    int opcao;

    do {
        printf("\n========== MENU DA FILA DE ESPERA ==========\n");
        printf("1 - Adicionar solicitação\n");
        printf("2 - Listar solicitações\n");
        printf("3 - Buscar solicitação por ID\n");
        printf("4 - Atender próxima solicitação\n");
        printf("0 - Voltar ao menu anterior\n");

        opcao = lerNumero("Opção: ");

        if (opcao == 1) {
            int cliente = lerNumero("ID do cliente: ");
            int quarto = lerNumero("Número do quarto: ");

            if (buscarClienteId(clientes, qtdClientes, cliente) == -1 || !buscarQuartoNumero(quartos, quarto)) {
                printf("Cliente ou quarto inexistente.\n"); continue;
            }

            char entrada[20], saida[20], descricao[150];

            lerTexto("Entrada (dd/mm/aaaa): ", entrada, sizeof(entrada));
            lerTexto("Saída (dd/mm/aaaa): ", saida, sizeof(saida));

            if (!validarDatasReserva(entrada, saida)) {
                printf("Datas inválidas.\n"); continue;
            }

            Espera *nova = criarSolicitacao(*proximoId, cliente, quarto, entrada, saida);

            if (!nova) {
                printf("Falha ao criar solicitação.\n"); continue;
            }

            enfilerar(fila, nova);

            snprintf(descricao, sizeof(descricao), "Solicitação %d adicionada à fila", *proximoId);

            salvarHistorico(historico, "Espera", "Entrada", descricao);

            (*proximoId)++;

        } else if (opcao == 2) listarFila(fila);

        else if (opcao == 3) {

            Espera *e = buscarSolicitacao(fila, lerNumero("ID da solicitação: "));

            if (e) imprimirSolicitacao(e);

            else printf("Solicitação não encontrada.\n");

        } else if (opcao == 4) {
            Espera *e = desenfilerar(fila);

            if (!e) printf("Fila vazia.\n");

            else {
                char descricao[150];
                snprintf(descricao, sizeof(descricao), "Solicitação %d retirada da fila", e->IdSolicitacao);

                salvarHistorico(historico, "Espera", "Saída", descricao);

                imprimirSolicitacao(e);

                free(e);
            }
        } else if (opcao != 0) printf("Opção inválida.\n");

    } while (opcao != 0);
}

void menuHistorico(PilhaHistorico *historico) {
    int opcao;

    do {
        printf("\n========== MENU DE HISTÓRICO ==========\n");
        printf("1 - Listar operações\n");
        printf("2 - Buscar operação por ID\n");
        printf("3 - Remover operação por ID\n");
        printf("0 - Voltar ao menu principal\n");

        opcao = lerNumero("Opção: ");

        if (opcao == 1) {
            listarHistorico(historico);

        } else if (opcao == 2) {
            buscarHistorico(historico, lerNumero("ID do registro: "));

        } else if (opcao == 3) {
            int id = lerNumero("ID do registro a remover: ");

            if (removerHistoricoPorId(historico, id)) {
                printf("Registro removido com sucesso.\n");
            } else {
                printf("Registro não encontrado.\n");
            }

        } else if (opcao != 0) {
            printf("Opção inválida.\n");
        }

    } while (opcao != 0);
}

void submenuAlgoritmosClientes(Cliente **clientes, int *qtdClientes, int *capacidadeClientes, int *proximoIdCliente) {
    int opcao;

    do {
        printf("\n========== CLIENTES DE TESTE ==========\n");
        printf("1 - Gerar clientes automaticamente\n");
        printf("2 - Listar clientes\n");
        printf("3 - Embaralhar clientes\n");
        printf("4 - Excluir todos os clientes\n");
        printf("0 - Voltar ao menu de algoritmos\n");

        opcao = lerNumero("\nOpção: ");

        switch (opcao) {
            case 1: {
                limparTela();
                int quantidadeDesejada = lerNumero("Digite a quantidade final de clientes desejada: ");
                gerarClientesTeste(clientes, qtdClientes, capacidadeClientes, proximoIdCliente, quantidadeDesejada);
            break;    
            }

            case 2: {
                limparTela();

                if (*qtdClientes == 0) {
                    printf("Não existem clientes cadastrados.\n");
                    break;
                }

                int qtdListagem = lerNumero(
                    "Digite a quantidade de clientes a ser exibida (0 para todos): "
                );

                if (qtdListagem < 0) {
                    printf("Quantidade inválida.\n");
                    break;
                }

                listarClientesQuantidade(*clientes, *qtdClientes, qtdListagem);

            break;
            }
            
            case 3:
                limparTela();

                if (*qtdClientes <= 1) {
                    printf("Quantidade insuficiente de clientes para embaralhar.\n");
                    break;
                }

                embaralharClientes(*clientes, *qtdClientes);

                printf("Clientes embaralhados com sucesso!\n");
            break;

            case 4: {
                int opcaoExclusao;

                do {
                    limparTela();

                    printf("Você confirma a exclusão? Essa é uma operação irreversível!\n");
                    printf("\n1 - Sim\n");
                    printf("2 - Não\n");
                    
                    opcaoExclusao = lerNumero("\nOpção: ");

                    switch (opcaoExclusao) {
                        case 1:
                            if (excluirTodosClientes(qtdClientes)) {
                                printf("Todos os clientes foram excluídos com sucesso!\n");
                            }
                        break;

                        case 2:
                            printf("Operação cancelada. Voltando ao menu anterior...\n");
                        break;

                        default:
                            printf("Opção inválida. Tente novamente.\n");
                        break;    

                    }

                } while (opcaoExclusao != 1 && opcaoExclusao != 2);

            break;
            }

            case 0:
                printf("Voltando ao menu anterior...\n");
            break;

            default:
                printf("Opção inválida. Tente novamente.\n");
            break;
        }
    } while (opcao != 0);
    
}

void submenuAlgoritmosTestesIndividuais(Cliente *clientes, int qtdClientes) {
    int opcao;

    do {
        printf("\n========== TESTES INDIVIDUAIS ==========\n");
        printf("1 - Bubble Sort\n");
        printf("2 - Insertion Sort\n");
        printf("3 - Selection Sort\n");
        printf("4 - Merge Sort\n");
        printf("5 - Quick Sort\n");
        printf("6 - Heap Sort\n");
        printf("0 - Voltar ao menu de algoritmos\n");

        opcao = lerNumero("\nOpção: ");

        switch (opcao) {

            case 1:
                executarTesteOrdenacao(clientes, qtdClientes, "BUBBLE SORT", bubbleSort);
                break;

            case 2:
                executarTesteOrdenacao(clientes, qtdClientes, "INSERTION SORT", insertionSort);
                break;

            case 3:
                executarTesteOrdenacao(clientes, qtdClientes, "SELECTION SORT", selectionSort);
                break;

            case 4:
                executarTesteOrdenacao(clientes, qtdClientes, "MERGE SORT", mergeSort);
                break;

            case 5:
                executarTesteOrdenacao(clientes, qtdClientes, "QUICK SORT", quickSort);
                break;

            case 6:
                executarTesteOrdenacao(clientes, qtdClientes, "HEAP SORT", heapSort);
                break;

            case 0:
                limparTela();
                printf("Voltando ao menu inicial...\n");
                break;

            default:
                printf("Opção inválida. Tente novamente.\n");
                break;
        }

    } while (opcao != 0);
}

static void executarTesteCompleto(Cliente *clientes, int qtdClientes, AlgoritmoOrdenacao algoritmo, const char *nome) {

    Cliente *copiaClientes = malloc(qtdClientes * sizeof(Cliente));

    if (copiaClientes == NULL) {
        printf("Erro ao alocar memória.\n");
        return;
    }

    memcpy(copiaClientes, clientes, qtdClientes * sizeof(Cliente));

    EstatisticasOrdenacao estatisticas = {0, 0};

    clock_t inicio = clock();

    algoritmo(copiaClientes, qtdClientes, &estatisticas);

    clock_t fim = clock();

    double tempoExecucao = (double)(fim - inicio) / CLOCKS_PER_SEC;

    printf("\n%s\n", nome);
    printf("Comparações: %llu\n", estatisticas.comparacoes);
    printf("Trocas: %llu\n", estatisticas.trocas);
    printf("Tempo de execução: %.6f segundos\n", tempoExecucao);

    free(copiaClientes);
}

void submenuAlgoritmosTestesCompletos(Cliente *clientes, int qtdClientes) {

    if (clientes == NULL || qtdClientes <= 0) {
        printf("Não existem clientes para realizar os testes.\n");
        return;
    }

    printf("\nDeseja executar os testes com todos os algoritmos?\n");
    printf("\n1 - Sim\n");
    printf("2 - Não\n");

    int confirmacao = lerNumero("\nOpção: ");

    if (confirmacao != 1) {
        return;
    }

    Cliente *vetorEmbaralhado = malloc(qtdClientes * sizeof(Cliente));

    if (vetorEmbaralhado == NULL) {
        printf("Erro ao alocar memória para realizar os testes.\n");
        return;
    }

    memcpy(vetorEmbaralhado, clientes, qtdClientes * sizeof(Cliente));

    embaralharClientes(vetorEmbaralhado, qtdClientes);

    printf("\n========== TESTES COMPLETOS ==========\n");
    printf("Quantidade de clientes: %d\n", qtdClientes);

    executarTesteCompleto(vetorEmbaralhado, qtdClientes, bubbleSort, "BUBBLE SORT");

    executarTesteCompleto(vetorEmbaralhado, qtdClientes, insertionSort, "INSERTION SORT");

    executarTesteCompleto(vetorEmbaralhado, qtdClientes, selectionSort, "SELECTION SORT");

    executarTesteCompleto(vetorEmbaralhado, qtdClientes, mergeSort, "MERGE SORT");

    executarTesteCompleto(vetorEmbaralhado, qtdClientes, quickSort, "QUICK SORT");

    executarTesteCompleto(vetorEmbaralhado, qtdClientes, heapSort, "HEAP SORT");

    free(vetorEmbaralhado);

    printf("\nTestes finalizados.\n\n");
}

void menuAlgoritmos(Cliente **clientes, int *qtdClientes, int *capacidadeClientes, int *proximoIdCliente){
    int opcao;

    do {
        printf("\n========== MENU DE ALGORITMOS DE ORDENAÇÃO ==========\n");
        printf("1 - Gerenciar clientes de teste\n");
        printf("2 - Executar testes individuais\n");
        printf("3 - Executar testes completos\n");
        printf("0 - Voltar ao menu principal\n");

        opcao = lerNumero("Opção: ");

        switch(opcao) {
            case 1:
                limparTela();
                submenuAlgoritmosClientes(clientes, qtdClientes, capacidadeClientes, proximoIdCliente);
            break;

            case 2:
                limparTela();
                submenuAlgoritmosTestesIndividuais(*clientes, *qtdClientes);
            break;

            case 3:
                limparTela();
                submenuAlgoritmosTestesCompletos(*clientes, *qtdClientes);
            break;

            case 0:
                limparTela();
                printf("Voltando ao menu inicial...\n");
            break;

            default:
                printf("Opção inválida. Tente novamente.\n");
            break;

        }
    } while(opcao != 0);
}
