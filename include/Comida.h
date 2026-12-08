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

    // Combina um pixel BGRA da comida com o pixel BGR do video
    void misturarPixel(const cv::Vec4b& comida, cv::Vec3b& video) const {
        double alfa = comida[3] / 255.0;
        for (int c = 0; c < 3; c++) {
            video[c] = cv::saturate_cast<uchar>(alfa * comida[c] + (1.0 - alfa) * video[c]);
        }
    }

    // Desenha a imagem pixel a pixel, recortando o que passar das bordas
    void desenharImagem(cv::Mat& quadro) const {
        // Intersecao entre a area da comida e a tela
        cv::Rect visivel = area & cv::Rect(0, 0, quadro.cols, quadro.rows);

        for (int y = visivel.y; y < visivel.y + visivel.height; y++) {
            for (int x = visivel.x; x < visivel.x + visivel.width; x++) {
                // Na imagem, a posicao e relativa ao canto da comida
                misturarPixel(imagem.at<cv::Vec4b>(y - area.y, x - area.x),
                              quadro.at<cv::Vec3b>(y, x));
            }
        }
    }

    // Desenha o circulo usado quando a comida nao tem imagem
    void desenharCirculo(cv::Mat& quadro) const {
        cv::Point centro(area.x + area.width / 2, area.y + area.height / 2);
        int raio = min(area.width, area.height) / 2;
        cv::circle(quadro, centro, raio, corProvisoria, -1);
    }

public:
    Comida(int largura = 80, int altura = 80, cv::Scalar cor = cv::Scalar(0, 0, 255))
        : corProvisoria(cor) {
        area.width = largura;
        area.height = altura;
    }

    // Carrega um PNG mantendo o canal alfa e ajusta ao tamanho da comida
    bool carregarImagem(const string& caminho) {
        imagem = cv::imread(caminho, cv::IMREAD_UNCHANGED);
        if (imagem.empty()) {
            cerr << "Erro: nao foi possivel carregar a imagem em " << caminho << endl;
            return false;
        }
        // O desenho exige 4 canais (BGRA) de 8 bits
        if (imagem.type() != CV_8UC4) {
            cerr << "Erro: a imagem nao tem canal alfa: " << caminho << endl;
            imagem.release();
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

    // Desenha a comida sobre o quadro da camera
    void desenhar(cv::Mat& quadro) override {
        if (imagem.empty()) {
            desenharCirculo(quadro);
        } else {
            desenharImagem(quadro);
        }
    }
};
