#ifndef PASSAGEIRO_H
#define PASSAGEIRO_H

#include <string>

using namespace std;

class Cidade;

class Passageiro {

private:

    string nome;

    Cidade* localAtual;

public:

    Passageiro(
        string nome,
        Cidade* localAtual
    );

    string getNome() const;

    Cidade* getLocalAtual() const;

    void setLocalAtual(Cidade* cidade);
};

#endif