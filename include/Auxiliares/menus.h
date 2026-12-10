#ifndef MENUS_H
#define MENUS_H

#include "Auxiliares/Espera.h"
#include "Auxiliares/historico.h"
#include "Entidades/cliente.h"
#include "Entidades/quarto.h"
#include "Entidades/reserva.h"

void submenuBuscarClientes(Cliente *clientes, int qtdClientes);

void menuClientes(Cliente **clientes, int *qtdClientes, int *capacidadeClientes, int *proximoIdCliente, PilhaHistorico *historico);

void menuQuartos(Quarto **raiz, PilhaHistorico *historico);

void menuReservas(ListaReservas *reservas, Cliente *clientes, int qtdClientes, Quarto *quartos, int *proximoId, PilhaHistorico *historico);

void menuEspera(FilaEspera *fila, Cliente *clientes, int qtdClientes, Quarto *quartos, int *proximoId, PilhaHistorico *historico);

void menuHistorico(PilhaHistorico *historico);

void submenuAlgoritmosClientes(Cliente **clientes, int *qtdClientes, int *capacidadeClientes, int *proximoIdCliente);

void submenuAlgoritmosTestesIndividuais(Cliente *clientes, int qtdClientes);

void submenuAlgoritmosTestesCompletos(Cliente *clientes, int qtdClientes);

void menuAlgoritmos(Cliente **clientes, int *qtdClientes, int *capacidadeClientes, int *proximoIdCliente);

#endif
