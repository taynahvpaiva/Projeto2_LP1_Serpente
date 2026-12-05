#pragma once

#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include "Comida.h"

using namespace std;

template <typename T>
T sortearDoVetor(const vector<T>& itens) {
    int indice = cv::theRNG().uniform(0, static_cast<int>(itens.size()));
    return itens[indice];
}

class GerenciadorComidas {
private:
    vector<Comida> comidasDisponiveis;
    Comida comidaAtual;
    int indiceAtual;
    int ultimoIndice;
    bool comidaAtiva;
    int larguraComida;
    int alturaComida;
    int margemTopoPlacar;

    void inicializarComidasPadrao() {
        vector<cv::Scalar> cores = {
            cv::Scalar(0, 0, 255),
            cv::Scalar(0, 215, 255),
            cv::Scalar(255, 100, 0),
            cv::Scalar(200, 0, 200),
            cv::Scalar(0, 200, 100)
        };
        for (const auto& cor : cores) {
            Comida c(larguraComida, alturaComida, cor);
            comidasDisponiveis.push_back(c);
        }
    }

public:
    GerenciadorComidas(int largura = 80, int altura = 80, int margemTopo = 60)
        : comidaAtual(largura, altura),
          indiceAtual(-1),
          ultimoIndice(-1),
          comidaAtiva(false),
          larguraComida(largura),
          alturaComida(altura),
          margemTopoPlacar(margemTopo) {
        inicializarComidasPadrao();
    }

    void adicionarComida(const string& caminhoImagem) {
        if (indiceAtual == -1 && ultimoIndice == -1 && comidasDisponiveis.size() == 5) {
            comidasDisponiveis.clear();
        }
        Comida nova(larguraComida, alturaComida);
        if (nova.carregarImagem(caminhoImagem)) {
            comidasDisponiveis.push_back(nova);
        }
    }

    bool estaSobreRosto(const cv::Rect& areaComida, const cv::Rect& areaRosto) const {
        if (areaRosto.area() <= 0) {
            return false;
        }
        return (areaComida & areaRosto).area() > 0;
    }

    void gerarNovaComida(int larguraTela, int alturaTela, const cv::Rect& areaRosto = cv::Rect()) {
        if (comidasDisponiveis.empty()) {
            return;
        }

        int maxX = max(1, larguraTela - larguraComida);
        int minY = min(margemTopoPlacar, max(0, alturaTela - alturaComida));
        int maxY = max(minY + 1, alturaTela - alturaComida);

        int maxTentativas = 100;
        bool posicaoValida = false;
        int posX = 0;
        int posY = minY;

        for (int tentativa = 0; tentativa < maxTentativas; tentativa++) {
            posX = cv::theRNG().uniform(0, maxX);
            posY = cv::theRNG().uniform(minY, maxY);

            cv::Rect candidata(posX, posY, larguraComida, alturaComida);
            if (!estaSobreRosto(candidata, areaRosto)) {
                posicaoValida = true;
                break;
            }
        }

        if (!posicaoValida) {
            comidaAtiva = false;
            return;
        }

        vector<int> indicesCandidatos;
        for (int i = 0; i < static_cast<int>(comidasDisponiveis.size()); i++) {
            if (i != ultimoIndice || comidasDisponiveis.size() == 1) {
                indicesCandidatos.push_back(i);
            }
        }

        indiceAtual = sortearDoVetor(indicesCandidatos);
        ultimoIndice = indiceAtual;

        comidaAtual = comidasDisponiveis[indiceAtual];
        comidaAtual.setPosicao(posX, posY);
        comidaAtiva = true;
    }

    void atualizar(int larguraTela, int alturaTela, const cv::Rect& areaRosto = cv::Rect()) {
        if (!comidaAtiva) {
            gerarNovaComida(larguraTela, alturaTela, areaRosto);
        }
    }

    bool verificarColisao(const cv::Rect& areaRosto) {
        if (!comidaAtiva || areaRosto.area() <= 0) {
            return false;
        }

        cv::Rect areaComida = comidaAtual.getArea();
        cv::Point centroComida(
            areaComida.x + areaComida.width / 2,
            areaComida.y + areaComida.height / 2
        );

        if (areaRosto.contains(centroComida)) {
            consumirComida();
            return true;
        }

        return false;
    }

    void desenhar(cv::Mat& quadro) {
        if (comidaAtiva) {
            comidaAtual.desenhar(quadro);
        }
    }

    void consumirComida() {
        comidaAtiva = false;
    }

    bool temComidaAtiva() const {
        return comidaAtiva;
    }

    cv::Rect getAreaComida() const {
        return comidaAtual.getArea();
    }
};