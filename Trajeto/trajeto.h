#ifndef TRAJETO_H
#define TRAJETO_H

#include "../Cidade/Cidade.h"

class Trajeto{
    private:
      Cidade* comeco;
      Cidade* fim;
      int dist;
      char tipoDeTrajeto;
    
    public:

     Trajeto(
        Cidade* comeco,
        Cidade* fim,
        char tipo,
        int distancia
    );
     Cidade* getComeco() const;

     Cidade* getFim() const;

     char getTipoDeTrajeto() const;

     int getDist() const;
};

#endif