#pragma once

#ifndef NOMINMAX
#define NOMINMAX  //nao deixa o windows.h criar as macros min e max
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>  //PlaySound; compila com -lwinmm

#include <iostream>
#include <string>
#include <thread>
#include "Som.h"

using namespace std;

class SomWindows : public Som {
private:
    //Roda na thread. Recebe uma copia do caminho pra nao depender do objeto
    static void reproduzir(string caminho) {
        //SND_SYNC espera o som acabar, mas so essa thread fica parada
        if (!PlaySoundA(caminho.c_str(), NULL, SND_FILENAME | SND_SYNC | SND_NODEFAULT)) {
            cerr << "Erro: nao foi possivel tocar o som em " << caminho << endl;
        }
    }

public:
    SomWindows(const string& caminho) : Som(caminho) {}

    //detach: a thread acaba sozinha quando o som termina
    void tocar() override {
        thread(reproduzir, caminhoArquivo).detach();
    }
};
