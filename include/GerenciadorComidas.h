#pragma once

#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include <random>
#include <ctime>
#include "Comida.h"

using namespace std;

template <typename T>
T sortearNoIntervalo(T minimo, T maximo, mt19937& gerador) {
    if (minimo >= maximo) {
        return minimo;
    }
    uniform_int_distribution<T> distribuicao(minimo, maximo);
    return distribuicao(gerador);
}

class GerenciadorComidas {
private:
    Comida comidaAtual;
    vector<string> caminhosImagens;
    vector<cv::Scalar> coresProvisorias;
    mt19937 geradorAleatorio;
    bool comidaAtiva;
    int larguraComida;
    int alturaComida;
    int margemSegurancaRosto;

    bool colideComRosto(const cv::Rect& areaComida, const cv::Rect& areaRosto) const {
        if (areaRosto.area() <= 0) {
            return false;
        }
        cv::Rect areaProtegida(
            areaRosto.x - margemSegurancaRosto,
            areaRosto.y - margemSegurancaRosto,
            areaRosto.width + 2 * margemSegurancaRosto,
            areaRosto.height + 2 * margemSegurancaRosto
        );
        return (areaComida & areaProtegida).area() > 0;
    }

public:
    GerenciadorComidas(int largura = 80, int altura = 80, int margemRosto = 20)
        : comidaAtual(largura, altura),
          geradorAleatorio(static_cast<unsigned int>(time(nullptr))),
          comidaAtiva(false),
          larguraComida(largura),
          alturaComida(altura),
          margemSegurancaRosto(margemRosto) {
        coresProvisorias = {
            cv::Scalar(0, 0, 255),
            cv::Scalar(0, 215, 255),
            cv::Scalar(255, 100, 0),
            cv::Scalar(200, 0, 200)
        };
    }

    void adicionarImagem(const string& caminho) {
        caminhosImagens.push_back(caminho);
    }

    void gerarNovaComida(int larguraTela, int alturaTela, const cv::Rect& areaRosto = cv::Rect()) {
        int maxX = max(0, larguraTela - larguraComida);
        int maxY = max(0, alturaTela - alturaComida);

        int posX = 0;
        int posY = 0;
        int maxTentativas = 50;

        for (int tentativa = 0; tentativa < maxTentativas; tentativa++) {
            posX = sortearNoIntervalo<int>(0, maxX, geradorAleatorio);
            posY = sortearNoIntervalo<int>(0, maxY, geradorAleatorio);

            cv::Rect candidata(posX, posY, larguraComida, alturaComida);
            if (!colideComRosto(candidata, areaRosto)) {
                break;
            }
        }

        comidaAtual = Comida(larguraComida, alturaComida);
        comidaAtual.setPosicao(posX, posY);

        if (!caminhosImagens.empty()) {
            int indiceImg = sortearNoIntervalo<int>(0, static_cast<int>(caminhosImagens.size()) - 1, geradorAleatorio);
            comidaAtual.carregarImagem(caminhosImagens[indiceImg]);
        } else {
            int indiceCor = sortearNoIntervalo<int>(0, static_cast<int>(coresProvisorias.size()) - 1, geradorAleatorio);
            comidaAtual.setCorProvisoria(coresProvisorias[indiceCor]);
        }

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

        if ((comidaAtual.getArea() & areaRosto).area() > 0) {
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