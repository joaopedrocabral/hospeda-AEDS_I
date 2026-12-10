#ifndef CLIENTE_H
#define CLIENTE_H

typedef struct {
    int id;
    char nome[100];
    char cpf[20];
    char telefone[20];
} Cliente;

int disponibilidadeClientes(Cliente **clientes, int qtdClientes, int *capacidadeClientes);

int inserirCliente(Cliente *clientes, int *qtdClientes, int idCliente, char nome[], char cpf[], char telefone[]);

int gerarClientesTeste(Cliente **clientes, int *qtdClientes, int *capacidadeClientes, int *proximoIdCliente, int quantidadeDesejada);

int removerCliente(Cliente *clientes, int *qtdClientes, int idCliente);

int buscarClienteId(Cliente *clientes, int qtdClientes, int idCliente);

int buscarClienteCpf(Cliente *clientes, int qtdClientes, char cpf[]);

int buscarClienteNome(Cliente *clientes, int qtdClientes, char nome[]);

void listarClientes(Cliente *clientes, int qtdClientes);
void listarClientesQuantidade(Cliente *clientes, int qtdClientes, int limite);

int validarNome(char nome[]);
void formatarNome(char nome[], char *nomeFormatado);

int validarCpf(char cpf[]);
void formatarCpf(char cpf[], char *cpfFormatado);

int validarTelefone(char telefone[]);
void formatarTelefone(char telefone[], char *telefoneFormatado);

void imprimirDadosCliente(Cliente *cliente);

int excluirTodosClientes(int *qtdClientes);

#endif