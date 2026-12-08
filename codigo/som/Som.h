#pragma once

#include <string>

using namespace std;

// Classe base: o jogo usa o som sem saber em qual sistema esta
class Som {
protected:
    string caminhoArquivo;

public:
    Som(const string& caminho) : caminhoArquivo(caminho) {}

    virtual ~Som() {}

    // Toca o arquivo sem parar o video; cada sistema faz do seu jeito
    virtual void tocar() = 0;
};
