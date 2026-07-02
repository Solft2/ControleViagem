#include "Transporte.h"
#include "../Cidade/Cidade.h"
#include <iostream>
Transporte::Transporte(
    string nome,
    char tipo,
    int capacidade,
    int velocidade,
    int distanciaDescansos,
    int tempoDescanso,
    Cidade* localAtual
) {
    this->nome = nome;
    this->tipo = tipo;
    this->capacidade = capacidade;
    this->velocidade = velocidade;
    this->distanciaDescansos = distanciaDescansos;
    this->tempoDescanso = tempoDescanso;
    this->tempoDescansoAtual = 0;
    this->localAtual = localAtual;
    this->emViagem = false;

    this->kmDescanso = 0;
}

string Transporte::getNome() const { return nome; }
char Transporte::getTipo() const { return tipo; }
int Transporte::getCapacidade() const { return capacidade; }
int Transporte::getVelocidade() const { return velocidade; }
int Transporte::getdistanciaDescansos() const { return distanciaDescansos; }
int Transporte::getTempoDescanso() const { return tempoDescanso; }
int Transporte::getTempoDescansoAtual() const { return tempoDescansoAtual; }
Cidade* Transporte::getLocalAtual() const { return localAtual; }
bool Transporte::estaEmViagem() const { return emViagem; }
void Transporte::setLocalAtual(Cidade* cidade) { localAtual = cidade; }
void Transporte::iniciarViagem() { emViagem = true; }
void Transporte::finalizarViagem() { emViagem = false; }
void Transporte::setTempoDescansoAtual(int horas) { tempoDescansoAtual = horas; }


void Transporte::acumularKm(int km) {
    if (tempoDescansoAtual > 0)
    { 
        return;
    }
    this->kmDescanso += km;

    if (this->kmDescanso >= this->distanciaDescansos) {
        this->tempoDescansoAtual = this->tempoDescanso;
        this->kmDescanso = 0;
        
        cout << "\nO transporte: " << this->nome 
             << " atingiu o limite percorrido e entrou em descanso por: " 
             << this->tempoDescanso << " horas!\n";
    }
}

bool Transporte::emDescanso() const {
    return this->tempoDescansoAtual > 0;
}

void Transporte::abaixarDescanso() {
    if (this->tempoDescansoAtual > 0) {
        this->tempoDescansoAtual--;
    }
}