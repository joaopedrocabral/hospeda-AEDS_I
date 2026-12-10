#include <stdlib.h>
#include <time.h>
#include "../include/ordenacao.h"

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