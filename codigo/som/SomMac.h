#pragma once

#include <cstdlib>  // system
#include <iostream>
#include <string>
#include <thread>
#include "Som.h"

using namespace std;

class SomMac : public Som {
private:
    // Roda na thread. Recebe uma copia do caminho, sem depender do objeto
    static void reproduzir(string caminho) {
        // afplay vem com o macOS; as aspas protegem caminhos com espacos
        string comando = "/usr/bin/afplay \"" + caminho + "\"";
        // system espera o som acabar, mas so esta thread fica parada
        if (system(comando.c_str()) != 0) {
            cerr << "Erro: nao foi possivel tocar o som em " << caminho << endl;
        }
    }

public:
    SomMac(const string& caminho) : Som(caminho) {}

    // detach: a thread termina sozinha quando o som acaba
    void tocar() override {
        thread(reproduzir, caminhoArquivo).detach();
    }
};
