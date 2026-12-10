#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <limits.h>
#include <stdint.h>
#include "../include/Entidades/cliente.h"

int disponibilidadeClientes(Cliente **clientes, int qtdClientes, int *capacidadeClientes) {

    if (clientes == NULL || capacidadeClientes == NULL || qtdClientes < 0 || *capacidadeClientes < 0 ||
        qtdClientes > *capacidadeClientes || (*clientes == NULL && *capacidadeClientes > 0)) {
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

int validarNome(char nome[]) {
    int contemLetras = 0;

    for (int i = 0; nome[i] != '\0'; i++) {

        if (isalpha((unsigned char)nome[i])) {

            contemLetras = 1;
        }
    }

    return contemLetras;
}

void formatarNome(char nome[], char *nomeFormatado) {
    size_t inicioNome = 0;
    size_t fimNome = strlen(nome);

    while (inicioNome < fimNome && nome[inicioNome] == ' ') {
        inicioNome++;
    }

    while (fimNome > inicioNome && nome[fimNome - 1] == ' ') {
        fimNome--;
    }

    size_t tamanhoNome = fimNome - inicioNome;
    memmove(nomeFormatado, nome + inicioNome, tamanhoNome);

    nomeFormatado[tamanhoNome] = '\0';
}

int validarCpf(char cpf[]) {
    int qtdDigitos = 0;

    for (int i = 0; cpf[i] != '\0'; i++) {

        if (isdigit((unsigned char)cpf[i])) {

            qtdDigitos++;

        } else if (cpf[i] != ' ') {

            return 0;
        }
    }

    return (qtdDigitos == 11) ? 1 : 0;
}

void formatarCpf(char cpf[], char *cpfFormatado) {
    int j = 0;

    for (int i = 0; cpf[i] != '\0'; i++) {

        if (isdigit(cpf[i])) {
            cpfFormatado[j] = cpf[i];
            j++;
        }
    }

    cpfFormatado[j] = '\0';
}

int validarTelefone(char telefone[]) {
    int qtdDigitos = 0;

    for (int i = 0; telefone[i] != '\0'; i++) {

        if (isdigit((unsigned char)telefone[i])) {

            qtdDigitos++;

        } else if (telefone[i] != ' ') {

            return 0;
        }
    }

    return (qtdDigitos == 11 || qtdDigitos == 10) ? 1 : 0;
}

void formatarTelefone(char telefone[], char *telefoneFormatado) {
    int j = 0;

    for (int i = 0; telefone[i] != '\0'; i++) {

        if (isdigit(telefone[i])) {
            telefoneFormatado[j] = telefone[i];
            j++;
        }
    }

    telefoneFormatado[j] = '\0';
}

void imprimirDadosCliente(Cliente *cliente) {
    if (cliente == NULL) {
        return;
    }

    printf("ID: %d\n", cliente->id);
    printf("Nome: %s\n", cliente->nome);

    printf("CPF: %.3s.%.3s.%.3s-%.2s\n", cliente->cpf, cliente->cpf + 3, cliente->cpf + 6,
           cliente->cpf + 9);

    if (strlen(cliente->telefone) == 11) {
        printf("Telefone: (%.2s) %.5s-%.4s\n", cliente->telefone, cliente->telefone + 2,
               cliente->telefone + 7);

    } else {
        printf("Telefone: (%.2s) %.4s-%.4s\n", cliente->telefone, cliente->telefone + 2,
               cliente->telefone + 6);
    }
}

int inserirCliente(Cliente *listaClientes, int *qtdClientes, int idCliente, char nome[], char cpf[], char telefone[]) {
    Cliente novoCliente;

    if (listaClientes == NULL || qtdClientes == NULL || nome == NULL || cpf == NULL || telefone == NULL || *qtdClientes < 0) {
        return 0;
    }

    if (!validarNome(nome)) {

        printf("ERRO! O nome digitado é inválido!\n");
        return 0;
    }

    if (!validarCpf(cpf)) {

        printf("ERRO! O CPF digitado é inválido!\n");
        return 0;
    }

    if (!validarTelefone(telefone)) {

        printf("ERRO! O Telefone digitado é inválido!\n");
        return 0;
    }

    novoCliente.id = idCliente;

    char nomeFormatado[100];
    formatarNome(nome, nomeFormatado);
    strcpy(novoCliente.nome, nomeFormatado);

    char cpfFormatado[20];
    formatarCpf(cpf, cpfFormatado);

    if (buscarClienteCpf(listaClientes, *qtdClientes, cpfFormatado) != -1) {
        printf("Já existe um cliente com esse CPF.\n");
        return 0;
    }

    strcpy(novoCliente.cpf, cpfFormatado);

    char telefoneFormatado[20];
    formatarTelefone(telefone, telefoneFormatado);
    strcpy(novoCliente.telefone, telefoneFormatado);

    listaClientes[*qtdClientes] = novoCliente;

    (*qtdClientes)++;

    return 1;
}

int removerCliente(Cliente *listaClientes, int *qtdClientes, int idCliente) {

    if (listaClientes == NULL || qtdClientes == NULL || *qtdClientes <= 0) {
        return 0;
    }

    int indiceCliente = buscarClienteId(listaClientes, *qtdClientes, idCliente);

    if (indiceCliente == -1) {
        printf("Cliente não encontrado!\n");
        return 0;
    }

    for (int i = indiceCliente; i < *qtdClientes - 1; i++) {

        listaClientes[i] = listaClientes[i + 1];
    }

    (*qtdClientes)--;

    return 1;
}

int buscarClienteId(Cliente *listaClientes, int qtdClientes, int idCliente) {

    if (listaClientes == NULL || qtdClientes <= 0) {
        return -1;
    }

    for (int i = 0; i < qtdClientes; i++) {

        if (listaClientes[i].id == idCliente) {
            return i;
        }
    }

    return -1;
};

int buscarClienteCpf(Cliente *listaClientes, int qtdClientes, char cpf[]) {

    if (listaClientes == NULL || cpf == NULL || qtdClientes <= 0) {
        return -1;
    }

    for (int i = 0; i < qtdClientes; i++) {

        if ((strcmp(listaClientes[i].cpf, cpf)) == 0) {
            return i;
        }
    }

    return -1;
};

int buscarClienteNome(Cliente *listaClientes, int qtdClientes, char nome[]) {

    if (listaClientes == NULL || nome == NULL || qtdClientes <= 0) {
        return -1;
    }

    for (int i = 0; i < qtdClientes; i++) {

        if ((strcmp(listaClientes[i].nome, nome)) == 0) {
            return i;
        }
    }

    return -1;
};

void listarClientes(Cliente *listaClientes, int qtdClientes) {

    if (listaClientes == NULL || qtdClientes <= 0) {
        return;
    }

    for (int i = 0; i < qtdClientes; i++) {

        imprimirDadosCliente(&listaClientes[i]);

        printf("\n-------------------------------------\n\n");
    }
}

void listarClientesQuantidade(Cliente *clientes, int qtdClientes, int limite) {

    if (clientes == NULL || qtdClientes <= 0 || limite < 0) {
        printf("Não existem clientes para listar ou os parâmetros são inválidos.\n");
        return;
    }

    int quantidadeExibir = limite;

    if (limite == 0 || limite > qtdClientes) {
        quantidadeExibir = qtdClientes;
    }

    for (int i = 0; i < quantidadeExibir; i++) {

        imprimirDadosCliente(&clientes[i]);

        printf("\n-------------------------------------\n\n");
    }

    printf("\nExibindo %d de %d clientes.\n", quantidadeExibir, qtdClientes);
}

int gerarClientesTeste(Cliente **clientes, int *qtdClientes, int *capacidadeClientes, int *proximoIdCliente, int quantidadeDesejada) {

    if (clientes == NULL || qtdClientes == NULL || capacidadeClientes == NULL ||
        (*clientes == NULL && *capacidadeClientes > 0) || *qtdClientes < 0 ||
        *capacidadeClientes < *qtdClientes || quantidadeDesejada <= *qtdClientes) {

        printf("ERRO! A quantidade de clientes a ser gerada precisa ser maior que a quantidade atual.");
        return 0;
    }

    int quantidadeGerar = quantidadeDesejada - *qtdClientes;

    if (quantidadeDesejada > *capacidadeClientes) {
        int novaCapacidade = *capacidadeClientes > 0 ? *capacidadeClientes : 1;

        while (novaCapacidade < quantidadeDesejada) {
            if (novaCapacidade > INT_MAX / 2) {
                novaCapacidade = quantidadeDesejada;
                break;
            }

            novaCapacidade *= 2;
        }

        if ((size_t)novaCapacidade > SIZE_MAX / sizeof(Cliente)) {
            return 0;
        }

        Cliente *clientesRedimensionados =
            realloc(*clientes, (size_t)novaCapacidade * sizeof(Cliente));

        if (clientesRedimensionados == NULL) {
            return 0;
        }

        *clientes = clientesRedimensionados;
        *capacidadeClientes = novaCapacidade;
    }

    printf("Será efetuado o cadastro de %d clientes.\n", quantidadeGerar);

    for (int i = 0; i < quantidadeGerar; i++) {

        Cliente novoCliente;

        novoCliente.id = *proximoIdCliente;

        snprintf(novoCliente.nome, sizeof(novoCliente.nome), "Cliente %d", novoCliente.id);

        snprintf(novoCliente.cpf, sizeof(novoCliente.cpf), "%011d", novoCliente.id);

        strcpy(novoCliente.telefone, "00000000000");

        (*clientes)[*qtdClientes] = novoCliente;

        (*qtdClientes)++;
        (*proximoIdCliente)++;
    }

    return 1;
}

int excluirTodosClientes(int *qtdClientes) {
    if (qtdClientes == NULL || *qtdClientes <= 0) {
        return 0;
    }

    *qtdClientes = 0;

    return 1;
}