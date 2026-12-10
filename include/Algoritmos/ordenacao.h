#ifndef ORDENACAO_H
#define ORDENACAO_H
#include "Entidades/cliente.h"

typedef struct {
    unsigned long long comparacoes;
    unsigned long long trocas;
} EstatisticasOrdenacao;

void embaralharClientes(Cliente *clientes, int qtdClientes);

void bubbleSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas);

void selectionSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas);

void insertionSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas);

void mergeSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas);

void quickSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas);

void heapSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas);

#endif