#pragma once

#include <fstream>
#include <iostream>
#include <string>

using namespace std;

class GerenciadorRecorde {
private:
    string caminhoArquivo;
    int recorde;

public:
    GerenciadorRecorde(const string& caminho) : caminhoArquivo(caminho), recorde(0) {
        carregar();
    }

    // Le o recorde salvo; sem arquivo ou com conteudo invalido, comeca em zero
    void carregar() {
        ifstream arquivo(caminhoArquivo);
        int valor = 0;
        if (arquivo >> valor && valor > 0) {
            recorde = valor;
        } else {
            recorde = 0;
        }
    }

    // Grava o recorde no arquivo, substituindo o valor anterior
    bool salvar() const {
        ofstream arquivo(caminhoArquivo);
        arquivo << recorde << endl;
        if (!arquivo) {
            cerr << "Erro: nao foi possivel salvar o recorde em " << caminhoArquivo << endl;
            return false;
        }
        return true;
    }

    // Se a pontuacao superar o recorde, atualiza e salva na hora
    void verificar(int pontos) {
        if (pontos > recorde) {
            recorde = pontos;
            salvar();
        }
    }

    int getRecorde() const {
        return recorde;
    }
};
