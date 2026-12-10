#include "Auxiliares/funcoesAuxiliares.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int entradaFinalizadaFlag;

int entradaFinalizada(void) {
    return entradaFinalizadaFlag;
}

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
        entradaFinalizadaFlag = 1;
        return -1;
    }

    if (sscanf(linha, "%d", &numero) != 1) {
        return -1;
    }

    return numero;
}

void lerTexto(const char *pergunta, char *texto, int tamanho) {
    if (texto == NULL || tamanho <= 0) {
        return;
    }

    printf("%s", pergunta);

    if (fgets(texto, tamanho, stdin) == NULL) {
        entradaFinalizadaFlag = 1;
        texto[0] = '\0';
        return;
    }

    size_t tamanhoLido = strcspn(texto, "\n");

    if (texto[tamanhoLido] == '\n') {
        texto[tamanhoLido] = '\0';
        return;
    }

    int caractere;

    while ((caractere = getchar()) != '\n' && caractere != EOF) {
    }

    if (caractere == EOF) {
        entradaFinalizadaFlag = 1;
    }
}
