#include <stdlib.h>
#include "Algoritmos/ordenacao.h"

void embaralharClientes(Cliente *clientes, int qtdClientes) {
    if (clientes == NULL || qtdClientes <= 1){
        return;
    }

    for (int i = qtdClientes - 1; i > 0; i--) {
        int indiceAleatorio = rand() % (i + 1);

        Cliente auxiliar = clientes[i];
        clientes[i] = clientes[indiceAleatorio];
        clientes[indiceAleatorio] = auxiliar;
    }
}

void bubbleSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas) {

    if (clientes == NULL || estatisticas == NULL || qtdClientes <= 1) {
        if (estatisticas != NULL) {
            estatisticas->comparacoes = 0;
            estatisticas->trocas = 0;
        }
        return;
    }

    estatisticas->comparacoes = 0;
    estatisticas->trocas = 0;

    for (int i = 0; i < qtdClientes - 1; i++) {

        int houveTroca = 0;

        for (int j = 0; j < qtdClientes - 1 - i; j++) {

            estatisticas->comparacoes++;

            if (clientes[j].id > clientes[j + 1].id) {

                Cliente auxiliar = clientes[j];
                clientes[j] = clientes[j + 1];
                clientes[j + 1] = auxiliar;

                estatisticas->trocas++;
                houveTroca = 1;
            }
        }

        if (!houveTroca) {
            break;
        }
    }
}

void insertionSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas) {

    if (clientes == NULL || estatisticas == NULL || qtdClientes <= 1) {
        if (estatisticas != NULL) {
            estatisticas->comparacoes = 0;
            estatisticas->trocas = 0;
        }
        return;
    }

    estatisticas->comparacoes = 0;
    estatisticas->trocas = 0;

    for (int i = 1; i < qtdClientes; i++) {

        Cliente auxiliar = clientes[i];
        int j = i - 1;

        while (j >= 0) {

            estatisticas->comparacoes++;

            if (clientes[j].id > auxiliar.id) {
                clientes[j + 1] = clientes[j];
                estatisticas->trocas++;
                j--;
            } else {
                break;
            }
        }

        clientes[j + 1] = auxiliar;
    }
}

void selectionSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas) {

    if (clientes == NULL || estatisticas == NULL || qtdClientes <= 1) {
        if (estatisticas != NULL) {
            estatisticas->comparacoes = 0;
            estatisticas->trocas = 0;
        }
        return;
    }

    estatisticas->comparacoes = 0;
    estatisticas->trocas = 0;

    for (int i = 0; i < qtdClientes - 1; i++) {

        int indiceMenor = i;

        for (int j = i + 1; j < qtdClientes; j++) {

            estatisticas->comparacoes++;

            if (clientes[j].id < clientes[indiceMenor].id) {
                indiceMenor = j;
            }
        }

        if (indiceMenor != i) {

            Cliente auxiliar = clientes[i];
            clientes[i] = clientes[indiceMenor];
            clientes[indiceMenor] = auxiliar;

            estatisticas->trocas++;
        }
    }
}

static void merge(Cliente *clientes, Cliente *auxiliar, int inicio, int meio, int fim, EstatisticasOrdenacao *estatisticas) {

    int i = inicio;
    int j = meio + 1;
    int k = inicio;

    while (i <= meio && j <= fim) {

        estatisticas->comparacoes++;

        if (clientes[i].id <= clientes[j].id) {
            auxiliar[k] = clientes[i];
            i++;
        } else {
            auxiliar[k] = clientes[j];
            j++;
        }

        estatisticas->trocas++;
        k++;
    }

    while (i <= meio) {
        auxiliar[k] = clientes[i];
        estatisticas->trocas++;
        i++;
        k++;
    }

    while (j <= fim) {
        auxiliar[k] = clientes[j];
        estatisticas->trocas++;
        j++;
        k++;
    }

    for (int p = inicio; p <= fim; p++) {
        clientes[p] = auxiliar[p];
        estatisticas->trocas++;
    }
}

static void mergeSortRecursivo(Cliente *clientes, Cliente *auxiliar, int inicio, int fim, EstatisticasOrdenacao *estatisticas) {

    if (inicio >= fim) {
        return;
    }

    int meio = inicio + (fim - inicio) / 2;

    mergeSortRecursivo(clientes, auxiliar, inicio, meio, estatisticas);

    mergeSortRecursivo(clientes, auxiliar, meio + 1, fim, estatisticas);

    merge(clientes, auxiliar, inicio, meio, fim, estatisticas);
}

void mergeSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas) {

    if (clientes == NULL || estatisticas == NULL || qtdClientes <= 1) {
        if (estatisticas != NULL) {
            estatisticas->comparacoes = 0;
            estatisticas->trocas = 0;
        }
        return;
    }

    estatisticas->comparacoes = 0;
    estatisticas->trocas = 0;

    Cliente *auxiliar = malloc((size_t)qtdClientes * sizeof(Cliente));

    if (auxiliar == NULL) {
        return;
    }

    mergeSortRecursivo(clientes, auxiliar, 0, qtdClientes - 1, estatisticas);

    free(auxiliar);
}

static int particionar(Cliente *clientes, int inicio, int fim, EstatisticasOrdenacao *estatisticas) {

    int pivo = clientes[fim].id;
    int i = inicio - 1;

    for (int j = inicio; j < fim; j++) {

        estatisticas->comparacoes++;

        if (clientes[j].id <= pivo) {

            i++;

            if (i != j) {
                Cliente auxiliar = clientes[i];
                clientes[i] = clientes[j];
                clientes[j] = auxiliar;

                estatisticas->trocas++;
            }
        }
    }

    if (i + 1 != fim) {
        Cliente auxiliar = clientes[i + 1];
        clientes[i + 1] = clientes[fim];
        clientes[fim] = auxiliar;

        estatisticas->trocas++;
    }

    return i + 1;
}

static void quickSortRecursivo(Cliente *clientes, int inicio, int fim, EstatisticasOrdenacao *estatisticas) {

    if (inicio < fim) {

        int indicePivo = particionar(clientes, inicio, fim, estatisticas);

        quickSortRecursivo(clientes, inicio, indicePivo - 1, estatisticas);

        quickSortRecursivo(clientes, indicePivo + 1, fim, estatisticas);
    }
}

void quickSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas) {

    if (clientes == NULL || estatisticas == NULL || qtdClientes <= 1) {
        if (estatisticas != NULL) {
            estatisticas->comparacoes = 0;
            estatisticas->trocas = 0;
        }
        return;
    }

    estatisticas->comparacoes = 0;
    estatisticas->trocas = 0;

    quickSortRecursivo(clientes, 0, qtdClientes - 1, estatisticas);
}

static void heapify(Cliente *clientes, int qtdClientes, int raiz, EstatisticasOrdenacao *estatisticas) {

    int maior = raiz;

    while (1) {
        int filhoEsquerdo = 2 * raiz + 1;
        int filhoDireito = 2 * raiz + 2;

        if (filhoEsquerdo < qtdClientes) {
            estatisticas->comparacoes++;

            if (clientes[filhoEsquerdo].id > clientes[maior].id) {
                maior = filhoEsquerdo;
            }
        }

        if (filhoDireito < qtdClientes) {
            estatisticas->comparacoes++;

            if (clientes[filhoDireito].id > clientes[maior].id) {
                maior = filhoDireito;
            }
        }

        if (maior == raiz) {
            break;
        }

        Cliente auxiliar = clientes[raiz];
        clientes[raiz] = clientes[maior];
        clientes[maior] = auxiliar;

        estatisticas->trocas++;

        raiz = maior;
    }
}

void heapSort(Cliente *clientes, int qtdClientes, EstatisticasOrdenacao *estatisticas) {

    if (clientes == NULL || estatisticas == NULL || qtdClientes <= 1) {
        if (estatisticas != NULL) {
            estatisticas->comparacoes = 0;
            estatisticas->trocas = 0;
        }
        return;
    }

    estatisticas->comparacoes = 0;
    estatisticas->trocas = 0;

    for (int i = qtdClientes / 2 - 1; i >= 0; i--) {
        heapify(clientes, qtdClientes, i, estatisticas);
    }

    for (int i = qtdClientes - 1; i > 0; i--) {

        Cliente auxiliar = clientes[0];
        clientes[0] = clientes[i];
        clientes[i] = auxiliar;

        estatisticas->trocas++;

        heapify(clientes, i, 0, estatisticas);
    }
}