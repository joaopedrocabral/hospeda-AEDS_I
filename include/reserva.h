#ifndef RESERVA_H
#define RESERVA_H

#include <time.h>
#include "cliente.h"
#include "quarto.h"

typedef enum { AGENDADA, EM_ANDAMENTO, FINALIZADA, CANCELADA } StatusReserva;

typedef struct {
    int id;
    int idCliente;
    int numeroQuarto;

    char dataCheckIn[11];
    char dataCheckOutPrevista[11];
    char dataCheckOutEfetiva[11];

    float valorTotal;
    float multa;

    StatusReserva status;
} Reserva;

typedef struct NoReserva {
    Reserva dados;
    struct NoReserva *proximo;
} NoReserva;

typedef struct {
    NoReserva *primeiro;
    NoReserva *ultimo;
} ListaReservas;

int inicializarListaReservas(ListaReservas *listaReservas);

int criarReserva(ListaReservas *listaReservas, Cliente *clientes, int qtdClientes, Quarto *arvoreQuartos, int idReserva, int idCliente, int numeroQuarto, char dataCheckIn[], char dataCheckOutPrevista[]);

int inserirReserva(ListaReservas *listaReservas, Reserva reserva);

NoReserva *buscarReservaId(ListaReservas *listaReservas, int idReserva);

void imprimirDadosReserva(Reserva *reserva, Cliente *clientes, int qtdClientes);
void listarReservas(ListaReservas *listaReservas, Cliente *clientes, int qtdClientes);
void listarReservasCliente(ListaReservas *listaReservas, Cliente *clientes, int qtdClientes, int idCliente);

int validarDatasReserva(char dataCheckIn[], char dataCheckOutPrevista[]);
int verificarDisponibilidadeQuarto(ListaReservas *listaReservas, int numeroQuarto, char dataCheckIn[], char dataCheckOutPrevista[]);

int cancelarReserva(ListaReservas *listaReservas, int idReserva, Quarto *arvoreQuartos);
int realizarCheckIn(ListaReservas *listaReservas, int idReserva, Quarto *arvoreQuartos);
int realizarCheckOut(ListaReservas *listaReservas, int idReserva, char dataCheckOutEfetiva[], Quarto *arvoreQuartos);

float calcularValorReserva(float valorDiaria, char dataCheckIn[], char dataCheckOutPrevista[]);
float calcularMulta(float valorDiaria, char dataCheckOutPrevista[], char dataCheckOutEfetiva[]);

int converterData(char data[], time_t *dataConvertida);

#endif