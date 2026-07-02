#include "Passageiro.h"
#include "../Cidade/Cidade.h"

Passageiro::Passageiro(
    string nome,
    Cidade* localAtual
) {
    this->nome = nome;
    this->localAtual = localAtual;
}

string Passageiro::getNome() const {
    return nome;
}

Cidade* Passageiro::getLocalAtual() const {
    return localAtual;
}

void Passageiro::setLocalAtual(Cidade* cidade) {
    localAtual = cidade;
}


