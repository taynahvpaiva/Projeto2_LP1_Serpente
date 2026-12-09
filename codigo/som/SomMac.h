#pragma once

#include <cstdlib>  //system
#include <iostream>
#include <string>
#include <thread>
#include "Som.h"

using namespace std;

class SomMac : public Som {
private:
    //Roda na thread. Recebe uma copia do caminho pra nao depender do objeto
    static void reproduzir(string caminho) {
        //afplay ja vem no macOS; as aspas seguram caminhos com espaco
        string comando = "/usr/bin/afplay \"" + caminho + "\"";
        //system espera o som acabar, mas so essa thread fica parada
        if (system(comando.c_str()) != 0) {
            cerr << "Erro: nao foi possivel tocar o som em " << caminho << endl;
        }
    }

public:
    SomMac(const string& caminho) : Som(caminho) {}

    //detach: a thread acaba sozinha quando o som termina
    void tocar() override {
        thread(reproduzir, caminhoArquivo).detach();
    }
};
