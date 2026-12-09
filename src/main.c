#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdint.h>
#include "../include/cliente.h"
#include "../include/quarto.h"
#include "../include/historico.h"
#include "../include/reserva.h"
#include "../include/Espera.h"

void limparTela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

int lerNumero(const char *pergunta) {
    char linha[80];
    int numero;

    printf("%s", pergunta);

    if (fgets(linha, sizeof(linha), stdin) == NULL) {
        return -1;
    }

    if (sscanf(linha, "%d", &numero) != 1) {
        return -1;
    }

    return numero;
}

void lerTexto(const char *pergunta, char *texto, int tamanho) {
    printf("%s", pergunta);

    if (fgets(texto, tamanho, stdin) == NULL) {
        texto[0] = '\0';
        return;
    }

    texto[strcspn(texto, "\n")] = '\0';
}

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

void submenuBuscarClientes(Cliente *clientes, int qtdClientes) {
    int opcao;

    do {
        printf("\n===== BUSCAR CLIENTE =====\n");
        printf("1 - Buscar por ID\n");
        printf("2 - Buscar por Nome\n");
        printf("3 - Buscar por CPF\n");
        printf("0 - Voltar\n");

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
                printf("Opcao invalida. Tente novamente.\n");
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

        opcao = lerNumero("\nEscolha uma opcao: ");

        switch (opcao) {
            case 1: {

                if (!disponibilidadeClientes(clientes, *qtdClientes, capacidadeClientes)) {
                    printf("Não é possível cadastrar novos clientes.\n");
                    break;
                }

                lerTexto("\nNome completo: ", nome, sizeof(nome));

                lerTexto("\nCPF (somente números): ", cpf, sizeof(cpf));

                lerTexto("Telefone (somente números): ", telefone, sizeof(telefone));

                limparTela();

                if (inserirCliente(*clientes, qtdClientes, *proximoIdCliente, nome, cpf, telefone)) {
                    char descricao[150];

                    snprintf(descricao, sizeof(descricao), "Cliente %d cadastrado: %s", *proximoIdCliente, (*clientes)[*qtdClientes - 1].nome);

                    salvarHistorico(historico, "Clientes", "Cadastro", descricao);

                    printf("\nCliente cadastrado com sucesso.\n");

                    (*proximoIdCliente)++;

                } else {
                    printf("\nNão foi possivel cadastrar o cliente.\n");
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
                    printf("Clientes Cadastrados: %d \n\n", *qtdClientes);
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
                                salvarHistorico(historico, "Clientes", "Remocao", descricao);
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
                printf("Opcao inválida. Tente novamente.\n");
                break;
        }

    } while (opcao != 0);
}

void listarQuartosDisponiveis(Quarto *raiz);

void menuQuartos(Quarto **raiz, PilhaHistorico *historico) {
    int opcao;

    do {
        printf("\n=== QUARTOS ===\n");
        printf("1 - Cadastrar\n");
        printf("2 - Buscar\n");
        printf("3 - Listar\n");
        printf("4 - Remover\n");
        printf("5 - Listar disponiveis\n");
        printf("0 - Voltar\n");

        opcao = lerNumero("Opcao: ");

        if (opcao == 1) {
            int numero = lerNumero("Numero do quarto: ");

            if (numero <= 0 || buscarQuartoNumero(*raiz, numero) != NULL) {
                printf("Numero invalido ou quarto ja cadastrado.\n");
                continue;
            }

            int tipo = lerNumero("Tipo: 1=Standard, 2=Deluxe, 3=Premium: ");
            int capacidade = lerNumero("Capacidade: ");
            char linha[80];
            float diaria;

            lerTexto("Valor da diaria (ex: 150.00): ", linha, sizeof(linha));

            if (tipo < 1 || tipo > 3 || capacidade <= 0 || sscanf(linha, "%f", &diaria) != 1 || diaria <= 0) {
                printf("Dados invalidos.\n");
                continue;
            }

            Quarto *novo = criarQuarto(numero, (TipoQuarto)(tipo - 1), capacidade, diaria, DISPONIVEL);

            if (novo == NULL) {
                printf("Erro de memoria.\n");
                continue;
            }

            *raiz = inserirQuartos(*raiz, novo);

            if (buscarQuartoNumero(*raiz, numero) != NULL) {
                char descricao[150];

                snprintf(descricao, sizeof(descricao), "Quarto %d cadastrado", numero);

                salvarHistorico(historico, "Quartos", "Cadastro", descricao);

                printf("Quarto cadastrado.\n");
            }

        } else if (opcao == 2) {
            int numero = lerNumero("Numero: ");
            Quarto *quarto = buscarQuartoNumero(*raiz, numero);

            if (quarto != NULL) {
                imprimirDadosQuarto(quarto);

            } else {
                printf("Quarto nao encontrado.\n");
            }

        } else if (opcao == 3) {
            if (*raiz == NULL) {
                printf("Nenhum quarto cadastrado.\n");

            } else {
                listarQuartos(*raiz);
            }

        } else if (opcao == 4) {
            int numero = lerNumero("Numero do quarto: ");
            Quarto *quarto = buscarQuartoNumero(*raiz, numero);

            if (quarto == NULL) {
                printf("Quarto nao encontrado.\n");
                continue;
            }

            if (quarto->Status != DISPONIVEL) {
                printf("Somente quartos disponiveis podem ser removidos.\n");
                continue;
            }

            if (lerNumero("Confirmar remocao? 1=Sim, 2=Nao: ") != 1) {
                continue;
            }

            *raiz = removerQuartos(*raiz, numero);

            if (buscarQuartoNumero(*raiz, numero) == NULL) {
                char descricao[150];

                snprintf(descricao, sizeof(descricao), "Quarto %d removido", numero);
                salvarHistorico(historico, "Quartos", "Remocao", descricao);
                printf("Quarto removido.\n");
            }

        } else if (opcao == 5) {
            listarQuartosDisponiveis(*raiz);

        } else if (opcao != 0) {
            printf("Opcao invalida.\n");
        }

    } while (opcao != 0);
}

void menuHistorico(PilhaHistorico *historico) {
    int opcao;

    do {
        printf("\n=== HISTORICO (PILHA) ===\n");
        printf("1 - Listar operacoes\n");
        printf("2 - Buscar por ID\n");
        printf("3 - Remover por ID\n");
        printf("0 - Voltar\n");

        opcao = lerNumero("Opcao: ");

        if (opcao == 1) {
            listarHistorico(historico);

        } else if (opcao == 2) {
            buscarHistorico(historico, lerNumero("ID do registro: "));

        } else if (opcao == 3) {
            int id = lerNumero("ID do registro a remover: ");

            if (removerHistoricoPorId(historico, id)) {
                printf("Registro removido com sucesso!\n");
            } else {
                printf("Registro nao encontrado.\n");
            }

        } else if (opcao != 0) {
            printf("Opcao invalida.\n");
        }

    } while (opcao != 0);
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

void menuReservas(ListaReservas *reservas, Cliente *clientes, int qtdClientes, Quarto *quartos, int *proximoId, PilhaHistorico *historico) {
    int opcao;

    do {
        printf("\n=== RESERVAS ===\n");
        printf("\n=== RESERVAS ===\n");
        printf("1 - Criar\n");
        printf("2 - Buscar por ID\n");
        printf("3 - Listar\n");
        printf("4 - Cancelar\n");
        printf("5 - Check-in\n");
        printf("6 - Check-out\n");
        printf("7 - Listar por cliente\n");
        printf("0 - Voltar\n");

        opcao = lerNumero("Opcao: ");

        if (opcao == 1) {
            int cliente = lerNumero("ID do cliente: ");
            int quarto = lerNumero("Numero do quarto: ");
            char entrada[20];
            char saida[20];
            char descricao[150];

            lerTexto("Check-in (dd/mm/aaaa): ", entrada, sizeof(entrada));
            lerTexto("Check-out previsto (dd/mm/aaaa): ", saida, sizeof(saida));

            if (!validarDatasReserva(entrada, saida)) {
                printf("Datas invalidas.\n");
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
                printf("Reserva nao encontrada.\n");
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
                    printf("Data invalida.\n");
                }
            }

            if (sucesso) {
                char descricao[150];

                snprintf(descricao, sizeof(descricao), "Reserva %d: %s", id, acao);

                salvarHistorico(historico, "Reservas", acao, descricao);

                printf("Operacao realizada.\n");
            }

        } else if (opcao != 0) {
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}

void menuEspera(FilaEspera *fila, Cliente *clientes, int qtdClientes, Quarto *quartos, int *proximoId, PilhaHistorico *historico) {
    int opcao;

    do {
        printf("\n=== FILA DE ESPERA ===\n");
        printf("1 - Adicionar\n");
        printf("2 - Listar\n");
        printf("3 - Buscar por ID\n");
        printf("4 - Atender próximo\n");
        printf("0 - Voltar\n");

        opcao = lerNumero("Opcao: ");

        if (opcao == 1) {
            int cliente = lerNumero("ID do cliente: ");
            int quarto = lerNumero("Numero do quarto: ");

            if (buscarClienteId(clientes, qtdClientes, cliente) == -1 || !buscarQuartoNumero(quartos, quarto)) {
                printf("Cliente ou quarto inexistente.\n"); continue;
            }

            char entrada[20], saida[20], descricao[150];

            lerTexto("Entrada (dd/mm/aaaa): ", entrada, sizeof(entrada));
            lerTexto("Saida (dd/mm/aaaa): ", saida, sizeof(saida));

            if (!validarDatasReserva(entrada, saida)) {
                printf("Datas invalidas.\n"); continue;
            }

            Espera *nova = criarSolicitacao(*proximoId, cliente, quarto, entrada, saida);

            if (!nova) {
                printf("Falha ao criar solicitacao.\n"); continue;
            }

            enfilerar(fila, nova);

            snprintf(descricao, sizeof(descricao), "Solicitacao %d adicionada a fila", *proximoId);

            salvarHistorico(historico, "Espera", "Entrada", descricao);

            (*proximoId)++;

        } else if (opcao == 2) listarFila(fila);

        else if (opcao == 3) {

            Espera *e = buscarSolicitacao(fila, lerNumero("ID da solicitacao: "));

            if (e) imprimirSolicitacao(e);

            else printf("Solicitacao nao encontrada.\n");

        } else if (opcao == 4) {
            Espera *e = desenfilerar(fila);

            if (!e) printf("Fila vazia.\n");

            else {
                char descricao[150];
                snprintf(descricao, sizeof(descricao), "Solicitacao %d retirada da fila", e->IdSolicitacao);

                salvarHistorico(historico, "Espera", "Saida", descricao);

                imprimirSolicitacao(e);

                free(e);
            }
        } else if (opcao != 0) printf("Opcao invalida.\n");

    } while (opcao != 0);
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

void submenuAlgoritmosClientes() {
    printf("Submenu Algoritmos Clientes");
}
void submenuAlgoritmosTestesIndividuais() {
    printf("Submenu Algoritmos Testes Individuais");
}
void submenuAlgoritmosTestesCompletos() {
    printf("Submenu Algoritmos Testes Completos");
}

void menuAlgoritmos(){
    int opcao;

    do {
        printf("========== ALGORITMOS DE ORDENAÇÃO ==========\n");
        printf("1 - Gerenciar clientes de teste\n");
        printf("2 - Executar testes individuais\n");
        printf("3 - Executar testes completos\n");
        printf("0 - Voltar\n");

        opcao = lerNumero("Opção: ");

        switch(opcao) {
            case 1:
                submenuAlgoritmosClientes();
            break;

            case 2:
                submenuAlgoritmosTestesIndividuais();
            break;

            case 3:
                submenuAlgoritmosTestesCompletos();
            break;

            case 0:
                printf("Voltando ao menu inicial...\n");
            break;

            default:
                printf("Opcao inválida. Tente novamente.\n");
            break;

        }
    } while(opcao != 0);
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
                menuAlgoritmos();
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
