#pragma once

#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include "Comida.h"

using namespace std;
using namespace cv;

template <typename T>
T sortearDoVetor(const vector<T>& itens) {
    int indice = theRNG().uniform(0, static_cast<int>(itens.size()));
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
    bool usandoCirculos;  // ainda so existem os circulos provisorios

    void inicializarComidasPadrao() {
        vector<Scalar> cores = {
            Scalar(0, 0, 255),
            Scalar(0, 215, 255),
            Scalar(255, 100, 0),
            Scalar(200, 0, 200),
            Scalar(0, 200, 100)
        };
        for (const auto& cor : cores) {
            Comida c(larguraComida, alturaComida, cor);
            comidasDisponiveis.push_back(c);
        }
    }

    // Regiao do nariz: 30% do rosto, no meio da largura e a 60% da altura
    Rect calcularAreaNariz(const Rect& rosto) const {
        int largura = rosto.width * 30 / 100;
        int altura = rosto.height * 30 / 100;
        int x = rosto.x + rosto.width / 2 - largura / 2;
        int y = rosto.y + rosto.height * 60 / 100 - altura / 2;
        return Rect(x, y, largura, altura);
    }

public:
    GerenciadorComidas(int largura = 80, int altura = 80, int margemTopo = 60)
        : comidaAtual(largura, altura),
          indiceAtual(-1),
          ultimoIndice(-1),
          comidaAtiva(false),
          larguraComida(largura),
          alturaComida(altura),
          margemTopoPlacar(margemTopo),
          usandoCirculos(true) {
        inicializarComidasPadrao();
    }

    void adicionarComida(const string& caminhoImagem) {
        Comida nova(larguraComida, alturaComida);
        // Imagem ausente: o erro ja foi avisado e o que existe continua valendo
        if (!nova.carregarImagem(caminhoImagem)) {
            return;
        }
        // A primeira foto valida substitui os circulos, uma unica vez
        if (usandoCirculos) {
            comidasDisponiveis.clear();
            usandoCirculos = false;
        }
        comidasDisponiveis.push_back(nova);
    }

    bool estaSobreRosto(const Rect& areaComida, const Rect& areaRosto) const {
        if (areaRosto.area() <= 0) {
            return false;
        }
        return (areaComida & areaRosto).area() > 0;
    }

    void gerarNovaComida(int larguraTela, int alturaTela, const Rect& areaRosto = Rect()) {
        if (comidasDisponiveis.empty()) {
            return;
        }

        // O nariz nao chega nas bordas, pois o rosto inteiro precisa caber no video.
        // Sem rosto detectado, estima um rosto com 1/3 da altura da tela
        int larguraRosto = areaRosto.area() > 0 ? areaRosto.width : alturaTela / 3;
        int alturaRosto = areaRosto.area() > 0 ? areaRosto.height : alturaTela / 3;
        int margemLado = max(0, larguraRosto * 42 / 100 - larguraComida / 2);
        int margemBaixo = max(0, alturaRosto * 32 / 100 - alturaComida / 2);
        int margemCima = max(margemTopoPlacar, alturaRosto * 52 / 100 - alturaComida / 2);

        int minX = min(margemLado, max(0, (larguraTela - larguraComida) / 2));
        int maxX = max(minX + 1, larguraTela - larguraComida - minX);
        int minY = min(margemCima, max(0, alturaTela - alturaComida));
        int maxY = max(minY + 1, alturaTela - alturaComida - margemBaixo);

        int maxTentativas = 100;
        bool posicaoValida = false;
        int posX = 0;
        int posY = minY;

        for (int tentativa = 0; tentativa < maxTentativas; tentativa++) {
            posX = theRNG().uniform(minX, maxX);
            posY = theRNG().uniform(minY, maxY);

            Rect candidata(posX, posY, larguraComida, alturaComida);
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

    void atualizar(int larguraTela, int alturaTela, const Rect& areaRosto = Rect()) {
        if (!comidaAtiva) {
            gerarNovaComida(larguraTela, alturaTela, areaRosto);
        }
    }

    bool verificarColisao(const Rect& areaRosto) {
        if (!comidaAtiva || areaRosto.area() <= 0) {
            return false;
        }

        Rect areaComida = comidaAtual.getArea();
        Point centroComida(
            areaComida.x + areaComida.width / 2,
            areaComida.y + areaComida.height / 2
        );

        // So conta quando o centro da comida chega na regiao do nariz
        if (calcularAreaNariz(areaRosto).contains(centroComida)) {
            consumirComida();
            return true;
        }

        return false;
    }

    void desenhar(Mat& quadro) {
        if (comidaAtiva) {
            comidaAtual.desenhar(quadro);
        }
    }

    void consumirComida() {
        comidaAtiva = false;
    }

    // Comida atual vista como elemento da tela, para o desenho polimorfico
    ElementoTela* getElementoComida() {
        return &comidaAtual;
    }

    bool temComidaAtiva() const {
        return comidaAtiva;
    }

    Rect getAreaComida() const {
        return comidaAtual.getArea();
    }
};