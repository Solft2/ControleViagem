#include <iostream>
#include <string>
#include <vector>
#include "Controlador/Controlador.h"

using namespace std;

void exibirMenu() {
    cout << "\n================ MENU DE CONTROLE ================\n";
    cout << "1 - Cadastrar Cidade          2 - Cadastrar Trajeto\n";
    cout << "3 - Cadastrar Transporte      4 - Cadastrar Passageiro\n";
    cout << "5 - Iniciar Viagem            6 - Avancar Horas\n";
    cout << "7 - Relatorio Passageiros     8 - Relatorio Transportes\n";
    cout << "9 - Relatorio Viagens         10 - Cidades Mais Visitadas\n";
    cout << "0 - Salvar e Sair\n";
    cout << "==================================================\n";
    cout << "Escolha uma opcao: ";
}

int main() {
    Controlador sistema;

    sistema.carregarCidades("tipos/cidades.txt");
    sistema.carregarTrajetos("tipos/trajetos.txt");
    sistema.carregarTransportes("tipos/transporte.txt");
    sistema.carregarPassageiros("tipos/passageiro.txt");

    int opcao = -1;
    while (opcao != 0) {
        exibirMenu();
        if (!(cin >> opcao)) {

            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[ERRO] Opcao invalida! Digite um numero.\n";
            continue;
        }
        cin.ignore(); 

        if (opcao == 1) {
            string nome;
            cout << "Nome da Cidade: ";
            getline(cin, nome);
            sistema.cadastrarCidade(nome);
        }
        else if (opcao == 2) {
            string orig, dest; char tipo; int dist;
            cout << "Cidade Origem: "; getline(cin, orig);
            cout << "Cidade Destino: "; getline(cin, dest);
            cout << "Tipo (T para Terrestre / A para Aereo): "; cin >> tipo;
            cout << "Distancia (em km): "; cin >> dist;
            sistema.cadastrarTrajeto(orig, dest, tipo, dist);
        }
        else if (opcao == 3) {
            string nome, cid; char tipo; int cap, vel, distD, tempoD;
            cout << "Nome do Veiculo: "; getline(cin, nome);
            cout << "Tipo (T / A): "; cin >> tipo;
            cout << "Capacidade: "; cin >> cap;
            cout << "Velocidade (km/h): "; cin >> vel;
            cout << "Distancia entre descansos: "; cin >> distD;
            cout << "Tempo de descanso (horas): "; cin >> tempoD;
            cin.ignore();
            cout << "Cidade onde o veiculo inicia: "; getline(cin, cid);
            sistema.cadastrarTransporte(nome, tipo, cap, vel, distD, tempoD, cid);
        }
        else if (opcao == 4) {
            string nome, cid;
            cout << "Nome do Passageiro: "; getline(cin, nome);
            cout << "Cidade Atual do Passageiro: "; getline(cin, cid);
            sistema.cadastrarPassageiro(nome, cid);
        }
        else if (opcao == 5) {
            string trans, orig, dest, pNome;
            vector<string> listaPassageiros;
            cout << "Nome do Transporte que vai usar: "; getline(cin, trans);
            cout << "Cidade de Origem: "; getline(cin, orig);
            cout << "Cidade de Destino Final: "; getline(cin, dest);
            
            cout << "Digite o nome dos passageiros que vao subir (digite 'fim' para encerrar a lista):\n";
            while (true) {
                cout << "-> "; getline(cin, pNome);
                if (pNome == "fim") break;
                listaPassageiros.push_back(pNome);
            }
            sistema.iniciarViagem(trans, listaPassageiros, orig, dest);
        }
        else if (opcao == 6) {
            int horas;
            cout << "Quantas horas deseja simular para o tempo avancar? ";
            cin >> horas;
            sistema.avancarHoras(horas);
        }
        else if (opcao == 7) {
            sistema.relatorioPassageiros();
        }
        else if (opcao == 8) {
            sistema.relatorioTransportes();
        }
        else if (opcao == 9) {
            sistema.relatorioViagens();
        }
        else if (opcao == 10) {
            sistema.relatorioCidadesMaisVisitadas();
        }
    }

    sistema.salvarTudo(); 

    cout << "\nSistema encerrado com sucesso!\n";
    return 0;
}