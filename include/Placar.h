#pragma once

#include <opencv2/opencv.hpp>
#include <string>
#include "ElementoTela.h"

using namespace std;

class Placar : public ElementoTela {
private:
    int pontuacao;
    int pontosPorComida;
    int recorde;
    int segundosRestantes;
    bool novoRecorde;

    // Largura em pixels que o texto vai ocupar, para alinhar na tela
    int larguraTexto(const string& texto) const {
        int base = 0;
        return cv::getTextSize(texto, cv::FONT_HERSHEY_SIMPLEX, 0.7, 2, &base).width;
    }

    // Texto com contorno preto, legivel sobre qualquer fundo do video
    void escrever(cv::Mat& quadro, const string& texto, int x, int y, cv::Scalar cor) const {
        // O contorno e o texto preto repetido, deslocado em volta da posicao
        for (int dx = -2; dx <= 2; dx += 2) {
            for (int dy = -2; dy <= 2; dy += 2) {
                cv::putText(quadro, texto, cv::Point(x + dx, y + dy), cv::FONT_HERSHEY_SIMPLEX,
                            0.7, cv::Scalar(0, 0, 0), 2);
            }
        }
        cv::putText(quadro, texto, cv::Point(x, y), cv::FONT_HERSHEY_SIMPLEX,
                    0.7, cor, 2);
    }

    // Linha do topo: pontos a esquerda, recorde no meio e tempo a direita
    void desenharInformacoes(cv::Mat& quadro) const {
        cv::Scalar branco(255, 255, 255);
        string pontos = "Pontuacao: " + to_string(pontuacao);
        string maior = "Recorde: " + to_string(recorde);
        string tempo = "Tempo: " + to_string(segundosRestantes);

        escrever(quadro, pontos, area.x, area.y, branco);
        escrever(quadro, maior, (quadro.cols - larguraTexto(maior)) / 2, area.y, branco);
        escrever(quadro, tempo, quadro.cols - larguraTexto(tempo) - area.x, area.y, branco);
    }

    // Segunda linha, ainda acima da regiao onde as comidas nascem
    void desenharAviso(cv::Mat& quadro) const {
        string aviso = "NOVO RECORDE";
        escrever(quadro, aviso, (quadro.cols - larguraTexto(aviso)) / 2, area.y + 28,
                 cv::Scalar(0, 255, 255));
    }

public:
    Placar(int pontosPorItem = 1, int posX = 15, int posY = 25)
        : pontuacao(0), pontosPorComida(pontosPorItem),
          recorde(0), segundosRestantes(0), novoRecorde(false) {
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

    // Recebe os dados que o placar apenas exibe
    void atualizar(int recordeAtual, int segundos, bool bateuRecorde) {
        recorde = recordeAtual;
        segundosRestantes = segundos;
        novoRecorde = bateuRecorde;
    }

    void desenhar(cv::Mat& quadro) override {
        desenharInformacoes(quadro);
        if (novoRecorde) {
            desenharAviso(quadro);
        }
    }
};