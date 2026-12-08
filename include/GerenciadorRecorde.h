#pragma once

#include <fstream>
#include <iostream>
#include <string>

using namespace std;

class GerenciadorRecorde {
private:
    string caminhoArquivo;
    int recorde;
    int recordeAnterior;  // recorde que existia quando a partida comecou
    bool novoRecorde;

public:
    GerenciadorRecorde(const string& caminho)
        : caminhoArquivo(caminho), recorde(0), recordeAnterior(0), novoRecorde(false) {
        carregar();
        resetarAviso();
    }

    // Inicio de partida: guarda o recorde a ser batido e apaga o aviso
    void resetarAviso() {
        recordeAnterior = recorde;
        novoRecorde = false;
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
        if (pontos > recordeAnterior) {
            novoRecorde = true;
        }
        if (pontos > recorde) {
            recorde = pontos;
            salvar();
        }
    }

    int getRecorde() const {
        return recorde;
    }

    bool isNovoRecorde() const {
        return novoRecorde;
    }
};
