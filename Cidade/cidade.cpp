#include "Cidade.h"

Cidade::Cidade(string nome) {
    this->nome = nome;
    this->visitas = 0;
}

string Cidade::getNome() const {
    return nome;
}

int Cidade::getVisitas() const {
    return visitas;
}

void Cidade::contVisita() {
    visitas++;
}