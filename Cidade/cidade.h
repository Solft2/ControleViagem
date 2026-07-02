#ifndef CIDADE_H
#define CIDADE_H

#include <string>
using namespace std;

class Cidade{
    private:
     string nome;
     int visitas;
    public:
     Cidade(string nome);

     string getNome() const;
     int getVisitas() const;

     void contVisita();
};

#endif