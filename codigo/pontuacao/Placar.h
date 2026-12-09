#pragma once

#include <opencv2/opencv.hpp>
#include <string>
#include "../jogo/ElementoTela.h"

using namespace std;
using namespace cv;

class Placar : public ElementoTela {
private:
    int pontuacao;
    int pontosPorComida;
    int recorde;
    int segundosRestantes;
    bool novoRecorde;

    //Largura em pixels que o texto vai ocupar, pra alinhar na tela
    int larguraTexto(const string& texto) const {
        int base = 0;
        return getTextSize(texto, FONT_HERSHEY_SIMPLEX, 0.7, 2, &base).width;
    }

    //Texto com contorno preto, da pra ler em cima de qualquer fundo do video
    void escrever(Mat& quadro, const string& texto, int x, int y, Scalar cor) const {
        //O contorno e o texto preto repetido, um pouquinho deslocado em volta da posicao
        for (int dx = -2; dx <= 2; dx += 2) {
            for (int dy = -2; dy <= 2; dy += 2) {
                putText(quadro, texto, Point(x + dx, y + dy), FONT_HERSHEY_SIMPLEX,
                        0.7, Scalar(0, 0, 0), 2);
            }
        }
        putText(quadro, texto, Point(x, y), FONT_HERSHEY_SIMPLEX,
                0.7, cor, 2);
    }

    //Linha do topo: pontos na esquerda, recorde no meio e tempo na direita
    void desenharInformacoes(Mat& quadro) const {
        Scalar branco(255, 255, 255);
        string pontos = "Pontuacao: " + to_string(pontuacao);
        string maior = "Recorde: " + to_string(recorde);
        string tempo = "Tempo: " + to_string(segundosRestantes);

        escrever(quadro, pontos, area.x, area.y, branco);
        escrever(quadro, maior, (quadro.cols - larguraTexto(maior)) / 2, area.y, branco);
        escrever(quadro, tempo, quadro.cols - larguraTexto(tempo) - area.x, area.y, branco);
    }

    //Segunda linha, ainda acima de onde as comidas aparecem
    void desenharAviso(Mat& quadro) const {
        string aviso = "NOVO RECORDE";
        escrever(quadro, aviso, (quadro.cols - larguraTexto(aviso)) / 2, area.y + 28,
                 Scalar(0, 255, 255));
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

    //Recebe os dados que o placar so mostra
    void atualizar(int recordeAtual, int segundos, bool bateuRecorde) {
        recorde = recordeAtual;
        segundosRestantes = segundos;
        novoRecorde = bateuRecorde;
    }

    void desenhar(Mat& quadro) override {
        desenharInformacoes(quadro);
        if (novoRecorde) {
            desenharAviso(quadro);
        }
    }
};