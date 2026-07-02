#include "Viagem.h"

#include "../Transporte/Transporte.h"
#include "../Passageiro/Passageiro.h"
#include "../Cidade/Cidade.h"
#include "../Trajeto/Trajeto.h"

#include <iostream>

using namespace std;

Viagem::Viagem(
    Transporte* transporte,
    const vector<Passageiro*>& passageiros,
    Cidade* comeco,
    Cidade* fim,
    Trajeto* trajetoAtual
)
{
    this->transporte = transporte;
    this->passageiros = passageiros;
    this->comeco = comeco;
    this->fim = fim;
    this->trajetoAtual = trajetoAtual;

    this->proxima = nullptr;

    this->emAndamento = false;
    this->concluida = false;

    double tempoBase =
        (double)trajetoAtual->getDist()
        / transporte->getVelocidade();

    this->horasRestantes = tempoBase;

}

void Viagem::iniciarViagem()
{
    emAndamento = true;
    concluida = false;

    transporte->setLocalAtual(nullptr); 
    for(Passageiro* p : passageiros) {
        p->setLocalAtual(nullptr);
    }
}

int Viagem::avancarHoras(int horas)
{
    if(!emAndamento || concluida)
        return horas;

    int horasGastas = 0;


    for (int i = 0; i < horas; i++) {
        
 
        if (transporte->emDescanso()) {
            transporte->abaixarDescanso(); 
            horasGastas++; 

            continue; 
        }


        horasGastas++;
        horasRestantes -= 1.0; 

        transporte->acumularKm(transporte->getVelocidade());

        if (horasRestantes <= 0) {
            concluida = true;
            emAndamento = false;

            transporte->finalizarViagem();
            transporte->setLocalAtual(fim);
            fim->contVisita(); 

            if (proxima == nullptr) {
                for (Passageiro* p : passageiros) {
                    p->setLocalAtual(fim);
                }
            }


            int excesso = horas - horasGastas;
            return (excesso > 0) ? excesso : 0;
        }
    }

    return 0; 
}

bool Viagem::isEmAndamento() const
{
    return emAndamento;
}

bool Viagem::isConcluida() const
{
    return concluida;
}

void Viagem::setProxima(Viagem* prox)
{
    proxima = prox;
}

Viagem* Viagem::getProxima() const
{
    return proxima;
}

Cidade* Viagem::getComeco() const
{
    return comeco;
}

Cidade* Viagem::getFim() const
{
    return fim;
}

Transporte* Viagem::getTransporte() const
{
    return transporte;
}

vector<Passageiro*> Viagem::getPassageiros() const
{
    return passageiros;
}

double Viagem::getHorasRestantes() const
{
    return horasRestantes;
}

void Viagem::relatarEstado() const
{
    cout << "\nViagem: \n";

    cout << "comeco: "
         << comeco->getNome()
         << endl;

    cout << "fim: "
         << fim->getNome()
         << endl;

    cout << "Transporte: "
         << transporte->getNome()
         << endl;

    cout << "Horas restantes: "
         << horasRestantes
         << endl;

    cout << "Passageiros:\n";

    for(Passageiro* p : passageiros)
    {
        cout << "- "
             << p->getNome()
             << endl;
    }

    cout << endl;
}



