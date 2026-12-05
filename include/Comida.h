#pragma once

#include <opencv2/opencv.hpp>
#include <string>
#include <iostream>
#include "ElementoTela.h"

using namespace std;

class Comida : public ElementoTela {
private:
    cv::Mat imagem;
    cv::Scalar corProvisoria;

public:
    Comida(int largura = 80, int altura = 80, cv::Scalar cor = cv::Scalar(0, 0, 255))
        : corProvisoria(cor) {
        area.width = largura;
        area.height = altura;
    }

    bool carregarImagem(const string& caminho) {
        imagem = cv::imread(caminho, cv::IMREAD_UNCHANGED);
        if (imagem.empty()) {
            cerr << "Erro: nao foi possivel carregar a imagem em " << caminho << endl;
            return false;
        }
        redimensionar(area.width, area.height);
        return true;
    }

    void redimensionar(int largura, int altura) {
        area.width = largura;
        area.height = altura;
        if (!imagem.empty()) {
            cv::resize(imagem, imagem, cv::Size(largura, altura), 0, 0, cv::INTER_AREA);
        }
    }

    void setCorProvisoria(cv::Scalar cor) {
        corProvisoria = cor;
    }

    void desenhar(cv::Mat& quadro) override {
        cv::Point centro(area.x + area.width / 2, area.y + area.height / 2);
        int raio = min(area.width, area.height) / 2;
        cv::circle(quadro, centro, raio, corProvisoria, -1);
    }
};
