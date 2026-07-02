#include "Trajeto.h"

Trajeto::Trajeto(
    Cidade* comeco,
    Cidade* fim,
    char tipoDeTrajeto,
    int dist
) {
    this->comeco = comeco;
    this->fim = fim;
    this->tipoDeTrajeto = tipoDeTrajeto;
    this->dist = dist;
}

Cidade* Trajeto::getComeco() const {
    return comeco;
}

Cidade* Trajeto::getFim() const {
    return fim;
}

char Trajeto::getTipoDeTrajeto() const {
    return tipoDeTrajeto;
}

int Trajeto::getDist() const {
    return dist;
}