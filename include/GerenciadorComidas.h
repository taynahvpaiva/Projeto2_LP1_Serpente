#pragma once

#include <opencv2/opencv.hpp>
#include <vector>
#include <string>
#include "Comida.h"

using namespace std;
using namespace cv;

template <typename T>
T sortearDoVetor(const vector<T>& itens) {
    int indice = theRNG().uniform(0, (int)itens.size());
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

    // Circulos coloridos, usados enquanto nao ha imagens
    void inicializarComidasPadrao() {
        vector<Scalar> cores;
        cores.push_back(Scalar(0, 0, 255));
        cores.push_back(Scalar(0, 215, 255));
        cores.push_back(Scalar(255, 100, 0));
        cores.push_back(Scalar(200, 0, 200));
        cores.push_back(Scalar(0, 200, 100));

        for (int i = 0; i < (int)cores.size(); i++) {
            comidasDisponiveis.push_back(Comida(larguraComida, alturaComida, cores[i]));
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

    // Regiao onde o canto da comida pode ser sorteado
    Rect calcularLimites(int larguraTela, int alturaTela, const Rect& areaRosto) const {
        // Sem rosto, estima um com 1/3 da altura da tela
        int larguraRosto = alturaTela / 3;
        int alturaRosto = alturaTela / 3;
        if (areaRosto.area() > 0) {
            larguraRosto = areaRosto.width;
            alturaRosto = areaRosto.height;
        }

        // O nariz nao chega nas bordas, pois o rosto inteiro precisa caber no video
        int margemLado = max(0, larguraRosto * 42 / 100 - larguraComida / 2);
        int margemBaixo = max(0, alturaRosto * 32 / 100 - alturaComida / 2);
        int margemCima = max(margemTopoPlacar, alturaRosto * 52 / 100 - alturaComida / 2);

        // min e max impedem que as margens passem do tamanho da tela
        int minX = min(margemLado, max(0, (larguraTela - larguraComida) / 2));
        int maxX = max(minX + 1, larguraTela - larguraComida - minX);
        int minY = min(margemCima, max(0, alturaTela - alturaComida));
        int maxY = max(minY + 1, alturaTela - alturaComida - margemBaixo);

        return Rect(minX, minY, maxX - minX, maxY - minY);
    }

    // Sorteia ate achar um lugar fora do rosto; desiste apos 100 tentativas
    bool sortearPosicao(const Rect& limites, const Rect& areaRosto, Point& posicao) const {
        for (int tentativa = 0; tentativa < 100; tentativa++) {
            posicao.x = theRNG().uniform(limites.x, limites.x + limites.width);
            posicao.y = theRNG().uniform(limites.y, limites.y + limites.height);

            Rect candidata(posicao.x, posicao.y, larguraComida, alturaComida);
            if (!estaSobreRosto(candidata, areaRosto)) {
                return true;
            }
        }
        return false;
    }

    // Sorteia uma imagem diferente da anterior
    int sortearImagem() const {
        vector<int> candidatos;
        int total = (int)comidasDisponiveis.size();
        for (int i = 0; i < total; i++) {
            if (i != ultimoIndice || total == 1) {
                candidatos.push_back(i);
            }
        }
        return sortearDoVetor(candidatos);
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

        Rect limites = calcularLimites(larguraTela, alturaTela, areaRosto);
        Point posicao;
        if (!sortearPosicao(limites, areaRosto, posicao)) {
            comidaAtiva = false;
            return;
        }

        indiceAtual = sortearImagem();
        ultimoIndice = indiceAtual;

        comidaAtual = comidasDisponiveis[indiceAtual];
        comidaAtual.setPosicao(posicao.x, posicao.y);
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