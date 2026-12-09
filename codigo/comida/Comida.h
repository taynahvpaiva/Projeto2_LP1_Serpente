#pragma once

#include <opencv2/opencv.hpp>
#include <string>
#include <iostream>
#include "../jogo/ElementoTela.h"

using namespace std;
using namespace cv;

class Comida : public ElementoTela {
private:
    Mat imagem;
    Scalar corProvisoria;

    //Mistura um pixel BGRA da comida com o pixel BGR do video
    void misturarPixel(const Vec4b& comida, Vec3b& video) const {
        double alfa = comida[3] / 255.0;
        for (int c = 0; c < 3; c++) {
            video[c] = saturate_cast<uchar>(alfa * comida[c] + (1.0 - alfa) * video[c]);
        }
    }

    //Desenha a imagem pixel a pixel e corta o que passar da borda
    void desenharImagem(Mat& quadro) const {
        //Parte da comida que realmente cabe na tela
        Rect visivel = area & Rect(0, 0, quadro.cols, quadro.rows);

        for (int y = visivel.y; y < visivel.y + visivel.height; y++) {
            for (int x = visivel.x; x < visivel.x + visivel.width; x++) {
                //Na imagem a posicao conta a partir do canto da comida
                misturarPixel(imagem.at<Vec4b>(y - area.y, x - area.x),
                              quadro.at<Vec3b>(y, x));
            }
        }
    }

    //Desenha o circulo que vale quando a comida nao tem imagem
    void desenharCirculo(Mat& quadro) const {
        Point centro(area.x + area.width / 2, area.y + area.height / 2);
        int raio = min(area.width, area.height) / 2;
        circle(quadro, centro, raio, corProvisoria, -1);
    }

public:
    Comida(int largura = 80, int altura = 80, Scalar cor = Scalar(0, 0, 255))
        : corProvisoria(cor) {
        area.width = largura;
        area.height = altura;
    }

    //Carrega o PNG sem perder o canal alfa e ajusta pro tamanho da comida
    bool carregarImagem(const string& caminho) {
        imagem = imread(caminho, IMREAD_UNCHANGED);
        if (imagem.empty()) {
            cerr << "Erro: nao foi possivel carregar a imagem em " << caminho << endl;
            return false;
        }
        //Pro desenho funcionar precisa de 4 canais (BGRA) de 8 bits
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
            resize(imagem, imagem, Size(largura, altura), 0, 0, INTER_AREA);
        }
    }

    void setCorProvisoria(Scalar cor) {
        corProvisoria = cor;
    }

    //Desenha a comida em cima do quadro da camera
    void desenhar(Mat& quadro) override {
        if (imagem.empty()) {
            desenharCirculo(quadro);
        } else {
            desenharImagem(quadro);
        }
    }
};
