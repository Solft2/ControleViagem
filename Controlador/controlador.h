#ifndef CONTROLADOR_H
#define CONTROLADOR_H

#include <vector>
#include <string>
#include <queue>
#include <map>

using namespace std;

class Cidade;
class Trajeto;
class Transporte;
class Passageiro;
class Viagem;

class Controlador {

private:

    vector<Cidade*> cidades;

    vector<Trajeto*> trajetos;

    vector<Transporte*> transportes;

    vector<Passageiro*> passageiros;

    vector<Viagem*> viagens;
    
    vector<Trajeto*> encontrarCaminhoBFS(Cidade* origem, Cidade* destino);

public:
     void testarRota(
        string origem,
        string destino
    );

    Controlador();

    ~Controlador();
 
    vector<Trajeto*> buscarMelhorRota(
    Cidade* origem,
    Cidade* destino
    );
    void carregarCidades(const std::string& caminhoArquivo);
    void carregarTrajetos(const std::string& caminhoArquivo);
    void carregarTransportes(const std::string& caminhoArquivo);
    void carregarPassageiros(const std::string& caminhoArquivo);

    void salvarCidades(const std::string& caminho);
    void salvarTrajetos(const std::string& caminho);
    void salvarTransportes(const std::string& caminho);
    void salvarPassageiros(const std::string& caminho);
    void salvarTudo();

    void cadastrarCidade(string nome);
    void cadastrarTrajeto(
        string origem,
        string destino,
        char tipo,
        int distancia
    );
    void cadastrarTransporte(
        string nome,
        char tipo,
        int capacidade,
        int velocidade,
        int distanciaDescanso,
        int tempoDescanso,
        string cidade
    );
    void cadastrarPassageiro(
        string nome,
        string cidade
    );


    Cidade* buscarCidade(string nome);

    Transporte* buscarTransporte(string nome);

    Passageiro* buscarPassageiro(string nome);

  

    void iniciarViagem(
        string nomeTransporte,
        vector<string> nomesPassageiros,
        string origem,
        string destino
    );

    void avancarHoras(int horas);


    void relatorioPassageiros();

    void relatorioTransportes();

    void relatorioViagens();

    void relatorioCidadesMaisVisitadas();



private:

};

#endif