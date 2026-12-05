#pragma once

#include <opencv2/opencv.hpp>
#include <string>
#include "ElementoTela.h"

using namespace std;

class Placar : public ElementoTela {
private:
    int pontuacao;
    int pontosPorComida;

public:
    Placar(int pontosPorItem = 10, int posX = 20, int posY = 45)
        : pontuacao(0), pontosPorComida(pontosPorItem) {
        area.x = posX;
        area.y = posY;
    }

    void adicionarPontos() {
        pontuacao += pontosPorComida;
    }

    void adicionarPontos(int valor) {
        pontuacao += valor;
    }

    void reiniciar() {
        pontuacao = 0;
    }

    int getPontuacao() const {
        return pontuacao;
    }

    void desenhar(cv::Mat& quadro) override {
        string texto = "Pontos: " + to_string(pontuacao);
        cv::putText(quadro, texto, cv::Point(area.x + 2, area.y + 2),
                    cv::FONT_HERSHEY_SIMPLEX, 1.0, cv::Scalar(0, 0, 0), 3);
        cv::putText(quadro, texto, cv::Point(area.x, area.y),
                    cv::FONT_HERSHEY_SIMPLEX, 1.0, cv::Scalar(255, 255, 255), 2);
    }
};