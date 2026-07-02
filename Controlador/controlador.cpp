#include "Controlador.h"

#include "../Cidade/Cidade.h"
#include "../Trajeto/Trajeto.h"
#include "../Transporte/Transporte.h"
#include "../Passageiro/Passageiro.h"
#include "../Viagem/Viagem.h"

#include <iostream>
#include <queue>
#include <map>
#include <algorithm>
#include <fstream>
#include <sstream>


using namespace std;

Controlador::Controlador()
{
}

Controlador::~Controlador()
{
    for(auto c : cidades)
        delete c;

    for(auto t : trajetos)
        delete t;

    for(auto t : transportes)
        delete t;

    for(auto p : passageiros)
        delete p;

    for(auto v : viagens)
        delete v;
}

Cidade* Controlador::buscarCidade(string nome)
{
    for(Cidade* c : cidades)
    {
        if(c->getNome() == nome)
            return c;
    }

    return nullptr;
}

Transporte* Controlador::buscarTransporte(string nome)
{
    for(Transporte* t : transportes)
    {
        if(t->getNome() == nome)
            return t;
    }

    return nullptr;
}

Passageiro* Controlador::buscarPassageiro(string nome)
{
    for(Passageiro* p : passageiros)
    {
        if(p->getNome() == nome)
            return p;
    }

    return nullptr;
}

void Controlador::cadastrarCidade(string nome)
{
    cidades.push_back(
        new Cidade(nome)
    );
}



void Controlador::cadastrarTrajeto(
    string origem,
    string destino,
    char tipo,
    int distancia
)
{
    Cidade* cOrigem =
        buscarCidade(origem);

    Cidade* cDestino =
        buscarCidade(destino);

    if(cOrigem == nullptr ||
       cDestino == nullptr)
    {
        cout << "Cidade nao encontrada\n";
        return;
    }

    trajetos.push_back(
        new Trajeto(
            cOrigem,
            cDestino,
            tipo,
            distancia
        )
    );
}

void Controlador::cadastrarTransporte(
    string nome,
    char tipo,
    int capacidade,
    int velocidade,
    int distanciaDescanso,
    int tempoDescanso,
    string cidade
)
{
    Cidade* c =
        buscarCidade(cidade);

    if(c == nullptr)
    {
        cout << "Cidade nao encontrada\n";
        return;
    }

    transportes.push_back(
        new Transporte(
            nome,
            tipo,
            capacidade,
            velocidade,
            distanciaDescanso,
            tempoDescanso,
            c
        )
    );
}

void Controlador::cadastrarPassageiro(
    string nome,
    string cidade
)
{
    Cidade* c =
        buscarCidade(cidade);

    if(c == nullptr)
    {
        cout << "Cidade nao encontrada\n";
        return;
    }

    passageiros.push_back(
        new Passageiro(nome, c)
    );
}

void Controlador::avancarHoras(int horas)
{
    int horasDisponiveis = horas;

    for(Viagem* v : viagens)
    {

        if(v->isEmAndamento() && !v->isConcluida())
        {
            Viagem* atual = v;
            

            while(atual != nullptr && horasDisponiveis > 0)
            {

                horasDisponiveis = atual->avancarHoras(horasDisponiveis);

           
                if(atual->isConcluida() && atual->getProxima() != nullptr)
                {
                    atual = atual->getProxima();
                    atual->iniciarViagem();
                }
                else
                {
                    atual = nullptr; 
                }
            }
            break; 
        }
    }
}
void Controlador::relatorioPassageiros()
{
    cout << "Passageiros: \n";

    if (passageiros.empty()) {
        cout << "Nenhum passageiro cadastrado no sistema.\n";
        return;
    }

    for (Passageiro* p : passageiros) {
        cout << p->getNome() << " - ";

        if (p->getLocalAtual() != nullptr) {
            cout << "Em " << p->getLocalAtual()->getNome() << "\n";
        } 
        else {
            cout << "Em transito\n";

            bool viagemEncontrada = false;
            for (Viagem* v : viagens) {
                if (v->isEmAndamento() && !v->isConcluida()) {
                    
                    for (Passageiro* passNaViagem : v->getPassageiros()) {
                        if (passNaViagem == p) {
                            cout << "  " << v->getComeco()->getNome() 
                                 << " -> " << v->getFim()->getNome() << "\n";
                            cout << "  Transporte: " << v->getTransporte()->getNome() << "\n";
                            viagemEncontrada = true;
                            break;
                        }
                    }
                }
                if (viagemEncontrada) break;
            }

            if (!viagemEncontrada) {
                cout << "  [Aviso] Dados de transito indisponiveis.\n";
            }
        }

    }
    }


void Controlador::relatorioTransportes()
{
    cout << "\nTransportes: \n";

    for(Transporte* t : transportes)
    {
        cout << t->getNome() << " - ";

        if (t->getLocalAtual() == nullptr) 
        {
            cout << "Em Trânsito" << endl;
        } 
        else 
        {
            cout << t->getLocalAtual()->getNome() << endl;
        }
    }
}
void Controlador::relatorioViagens()
{
    cout << "\nViagens: \n";

    for(Viagem* v : viagens)
    {
        if(v->isEmAndamento())
        {
            v->relatarEstado();
        }
    }
}
bool compararVisitas(Cidade* a, Cidade* b) {
    return a->getVisitas() > b->getVisitas();
}

void Controlador::relatorioCidadesMaisVisitadas() {
    cout << "\nCidades mais visitadas: \n";

    vector<Cidade*> cidadesOrdenadas = cidades;

    sort(cidadesOrdenadas.begin(), cidadesOrdenadas.end(), compararVisitas);

    int posicao = 1;
    for (Cidade* c : cidadesOrdenadas) {
        cout << posicao << "Lugar: " << c->getNome() 
             << " - " << c->getVisitas() << " visita(s)" << endl;
        posicao++;
    }
}

vector<Trajeto*> Controlador::buscarMelhorRota(
    Cidade* origem,
    Cidade* destino
)
{
   vector<Trajeto*> rotaFinal;
    if (origem == destino || origem == nullptr || destino == nullptr) {
        return rotaFinal;
    }

    queue<Cidade*> fila;
    map<Cidade*, Trajeto*> veioDeTrajeto; 
    map<Cidade*, bool> visitado;

    fila.push(origem);
    visitado[origem] = true;

    bool encontrouDestino = false;

    while (!fila.empty()) {
        Cidade* atual = fila.front();
        fila.pop();

        if (atual == destino) {
            encontrouDestino = true;
            break;
        }

        for (Trajeto* t : trajetos) {

            if (t->getComeco() == atual) { 
                Cidade* vizinha = t->getFim();

                if (!visitado[vizinha]) {
                    visitado[vizinha] = true;
                    veioDeTrajeto[vizinha] = t; 
                    fila.push(vizinha);
                }
            }
        }
    }

    if (encontrouDestino) {
        Cidade* passo = destino;
        while (passo != origem) {
            Trajeto* t = veioDeTrajeto[passo];
            rotaFinal.push_back(t);
            passo = t->getComeco(); 
        }

        reverse(rotaFinal.begin(), rotaFinal.end());
    }

    return rotaFinal;
}
void Controlador::testarRota(
    string origem,
    string destino
)
{
    Cidade* cOrigem =
        buscarCidade(origem);

    Cidade* cDestino =
        buscarCidade(destino);

    vector<Trajeto*> rota =
        buscarMelhorRota(
            cOrigem,
            cDestino
        );

    cout << "\nROTA:\n";

    for(Trajeto* t : rota)
    {
        cout
        << t->getComeco()->getNome()
        << " -> "
        << t->getFim()->getNome()
        << endl;
    }
}
void Controlador::iniciarViagem(
    string nomeTransporte,
    vector<string> nomesPassageiros,
    string origem,
    string destino
)
{
    Transporte* transporte =
        buscarTransporte(nomeTransporte);

    if(transporte == nullptr)
    {
        cout << "Transporte nao encontrado\n";
        return;
    }

    if(transporte->estaEmViagem())
    {
        cout << "Transporte ja esta em viagem\n";
        return;
    }

    Cidade* cidadeOrigem =
        buscarCidade(origem);

    Cidade* cidadeDestino =
        buscarCidade(destino);

    if(cidadeOrigem == nullptr ||
       cidadeDestino == nullptr)
    {
        cout << "Cidade nao encontrada\n";
        return;
    }

    if(transporte->getLocalAtual() != cidadeOrigem)
    {
        cout << "Transporte nao esta na cidade de origem\n";
        return;
    }

    vector<Passageiro*> passageirosViagem;

    for(string nome : nomesPassageiros)
    {
        Passageiro* p =
            buscarPassageiro(nome);

        if(p == nullptr)
        {
            cout << "Passageiro "
                 << nome
                 << " nao encontrado\n";

            return;
        }

        passageirosViagem.push_back(p);
    }

    if(
        passageirosViagem.size()
        >
        transporte->getCapacidade()
    )
    {
        cout << "Capacidade excedida\n";
        return;
    }

    vector<Trajeto*> rota =
        buscarMelhorRota(
            cidadeOrigem,
            cidadeDestino
        );

    if(rota.empty())
    {
        cout << "Nao existe rota\n";
        return;
    }

    Viagem* primeira = nullptr;
    Viagem* anterior = nullptr;

   for(Trajeto* t : rota)
{
    Viagem* atual =
        new Viagem(
            transporte,
            passageirosViagem,
            t->getComeco(),
            t->getFim(),
            t
        );

    viagens.push_back(atual);

    if(primeira == nullptr)
        primeira = atual;

    if(anterior != nullptr)
        anterior->setProxima(atual);

    anterior = atual;
}


    if(primeira != nullptr)
{
    primeira->iniciarViagem();
}
    cout
    << "Viagem criada com "
    << rota.size()
    << " trecho(s)\n";
}

void Controlador::carregarCidades(const string& caminhoArquivo) {
    ifstream arquivo(caminhoArquivo);

    
    if (!arquivo.is_open()) {
        cout << "[ERRO] Nao foi possivel abrir o arquivo de cidades: " << caminhoArquivo << endl;
        return;
    }

    string nomeCidade;
    int contador = 0;

    while (getline(arquivo, nomeCidade)) {

        if (!nomeCidade.empty() && nomeCidade.back() == '\r') {
            nomeCidade.pop_back();
        }

        if (!nomeCidade.empty()) {
            this->cadastrarCidade(nomeCidade);
            contador++;
        }
    }

    arquivo.close();
    cout << "[PERSISTÊNCIA] " << contador << " cidades carregadas com sucesso de " << caminhoArquivo << "!\n";
}
void Controlador::carregarTrajetos(const string& caminhoArquivo) {
    ifstream arquivo(caminhoArquivo);
    if (!arquivo.is_open()) {
        cout << "[ERRO] Nao foi possivel abrir o arquivo de trajetos: " << caminhoArquivo << endl;
        return;
    }

    string linha;
    int contador = 0;

    while (getline(arquivo, linha)) {
        if (linha.empty()) continue;

        stringstream ss(linha);
        string origem, destino, tipoStr, distStr;

        getline(ss, origem, ',');
        getline(ss, destino, ',');
        getline(ss, tipoStr, ',');
        getline(ss, distStr, ',');

        if (!origem.empty() && !destino.empty() && !tipoStr.empty() && !distStr.empty()) {
            char tipo = tipoStr[0];
            int distancia = stoi(distStr); 


            this->cadastrarTrajeto(origem, destino, tipo, distancia);
            contador++;
        }
    }

    arquivo.close();
    cout << "[PERSISTÊNCIA] " << contador << " trajetos carregados com sucesso de " << caminhoArquivo << "!\n";
}
void Controlador::carregarTransportes(const string& caminhoArquivo) {
    ifstream arquivo(caminhoArquivo);
    if (!arquivo.is_open()) {
        cout << "[ERRO] Nao foi possivel abrir o arquivo de transportes.\n";
        return;
    }

    string linha;
    int contador = 0;
    while (getline(arquivo, linha)) {
        if (linha.empty()) continue;

        stringstream ss(linha);
        string nome, tipoStr, capStr, velStr, distDStr, tempoDStr, cidadeAtual;

        getline(ss, nome, ',');
        getline(ss, tipoStr, ',');
        getline(ss, capStr, ',');
        getline(ss, velStr, ',');
        getline(ss, distDStr, ',');
        getline(ss, tempoDStr, ',');
        getline(ss, cidadeAtual, ',');

        if (!nome.empty() && !cidadeAtual.empty()) {
            char tipo = tipoStr[0];
            int capacidade = stoi(capStr);
            int velocidade = stoi(velStr);
            int distDescanso = stoi(distDStr);
            int tempoDescanso = stoi(tempoDStr);

            this->cadastrarTransporte(nome, tipo, capacidade, velocidade, distDescanso, tempoDescanso, cidadeAtual);
            contador++;
        }
    }
    arquivo.close();
    cout << "[PERSISTÊNCIA] " << contador << " transportes carregados com sucesso!\n";
}

void Controlador::carregarPassageiros(const string& caminhoArquivo) {
    ifstream arquivo(caminhoArquivo);
    if (!arquivo.is_open()) {
        cout << "[ERRO] Nao foi possivel abrir o arquivo de passageiros.\n";
        return;
    }

    string linha;
    int contador = 0;
    while (getline(arquivo, linha)) {
        if (linha.empty()) continue;

        stringstream ss(linha);
        string nome, cidadeAtual;

        getline(ss, nome, ',');
        getline(ss, cidadeAtual, ',');

        if (!nome.empty() && !cidadeAtual.empty()) {
            if (cidadeAtual.back() == '\r') cidadeAtual.pop_back();

            this->cadastrarPassageiro(nome, cidadeAtual);
            contador++;
        }
    }
    arquivo.close();
    cout << "[PERSISTÊNCIA] " << contador << " passageiros carregados com sucesso!\n";
}

void Controlador::salvarCidades(const string& caminho) {
    ofstream arq(caminho);
    if (!arq.is_open()) return;
    for (Cidade* c : cidades) arq << c->getNome() << "\n";
    arq.close();
}

void Controlador::salvarTrajetos(const string& caminho) {
    ofstream arq(caminho);
    if (!arq.is_open()) return;
    for (Trajeto* t : trajetos) {
        arq << t->getComeco()->getNome() << ","
            << t->getFim()->getNome() << ","
            << t->getTipoDeTrajeto() << ","
            << t->getDist() << "\n";
    }
    arq.close();
}

void Controlador::salvarTransportes(const string& caminho) {
    ofstream arq(caminho);
    if (!arq.is_open()) return;
    for (Transporte* t : transportes) {
        arq << t->getNome() << ","
            << t->getTipo() << ","
            << t->getCapacidade() << ","
            << t->getVelocidade() << ","
            << t->getdistanciaDescansos() << ","
            << t->getTempoDescanso() << ","
            << (t->getLocalAtual() ? t->getLocalAtual()->getNome() : "EmTransito") << "\n";
    }
    arq.close();
}

void Controlador::salvarPassageiros(const string& caminho) {
    ofstream arq(caminho);
    if (!arq.is_open()) return;
    for (Passageiro* p : passageiros) {
        arq << p->getNome() << ","
            << (p->getLocalAtual() ? p->getLocalAtual()->getNome() : "EmTransito") << "\n";
    }
    arq.close();
}

void Controlador::salvarTudo() {
    salvarCidades("tipos/cidades.txt");
    salvarTrajetos("tipos/trajeto.txt");
    salvarTransportes("tipos/transporte.txt");
    salvarPassageiros("tipos/passageiro.txt");
    cout << "[PERSISTENCIA] Todos os dados foram salvos com sucesso!\n";
}