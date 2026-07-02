#ifndef TRANSPORTE_H
#define TRANSPORTE_H

#include <string>

using namespace std;

class Cidade;

class Transporte {

private:

    string nome;

    char tipo;

    int capacidade;

    int velocidade;

    int distanciaDescansos;

    int tempoDescanso;

    int tempoDescansoAtual;

    Cidade* localAtual;

    bool emViagem;

    int kmDescanso
    
  ;

public:

    Transporte(
        string nome,
        char tipo,
        int capacidade,
        int velocidade,
        int distanciaDescansos,
        int tempoDescanso,
        Cidade* localAtual
        
    );

    string getNome() const;

    char getTipo() const;

    int getCapacidade() const;

    int getVelocidade() const;

    int getdistanciaDescansos() const;

    int getTempoDescanso() const;

    int getTempoDescansoAtual() const;

    Cidade* getLocalAtual() const;

    bool estaEmViagem() const;

    void setLocalAtual(Cidade* cidade);

    void iniciarViagem();

    void finalizarViagem();

    void setTempoDescansoAtual(int horas);

    void acumularKm(int km);
    bool emDescanso() const;
    void abaixarDescanso();
};

#endif