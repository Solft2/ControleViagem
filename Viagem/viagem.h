#ifndef VIAGEM_H
#define VIAGEM_H

#include <vector>

using namespace std;

class Transporte;
class Passageiro;
class Cidade;
class Trajeto;

class Viagem {

private:

    Transporte* transporte;

    vector<Passageiro*> passageiros;

    Cidade* comeco;
    Cidade* fim;

    Trajeto* trajetoAtual;

    Viagem* proxima;

    double horasRestantes;

    bool emAndamento;

    bool concluida;

public:

    Viagem(
        Transporte* transporte,
        const vector<Passageiro*>& passageiros,
        Cidade* comeco,
        Cidade* fim,
        Trajeto* trajetoAtual
    );

    void iniciarViagem();

    int avancarHoras(int horas);

    bool isEmAndamento() const;

    bool isConcluida() const;

    void setProxima(Viagem* prox);

    Viagem* getProxima() const;

    Cidade* getComeco() const;

    Cidade* getFim() const;

    Transporte* getTransporte() const;

    vector<Passageiro*> getPassageiros() const;

    double getHorasRestantes() const;

    void relatarEstado() const;
};

#endif