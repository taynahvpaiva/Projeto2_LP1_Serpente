#pragma once

#include <opencv2/opencv.hpp>
// No OpenCV 5 o CascadeClassifier fica no xobjdetect; no 4, o opencv.hpp ja traz
#if CV_VERSION_MAJOR >= 5
#include <opencv2/xobjdetect.hpp>
#endif
#include <vector>
#include <list>
#include <string>
#include <iostream>
#include <algorithm>

using namespace std;
using namespace cv;

class DetectorFace {
private:
    CascadeClassifier classificador;
    list<Rect> historicoRostos;
    Rect rostoAtual;
    bool rostoDetectado;
    int quadrosSemRosto;
    int contadorQuadros;
    double fatorReducao;
    size_t tamanhoHistorico;

    Mat prepararImagem(const Mat& quadro) {
        Mat cinza, reduzida;
        cvtColor(quadro, cinza, COLOR_BGR2GRAY);
        resize(cinza, reduzida, Size(), fatorReducao, fatorReducao, INTER_LINEAR);
        equalizeHist(reduzida, reduzida);
        return reduzida;
    }

    Rect escolherMaiorRosto(const vector<Rect>& rostos, int offsetX = 0, int offsetY = 0) {
        Rect maior(0, 0, 0, 0);
        for (const Rect& r : rostos) {
            if (r.area() > maior.area()) {
                maior = r;
            }
        }
        double escalaInversa = 1.0 / fatorReducao;
        return Rect(
            (int)(maior.x * escalaInversa) + offsetX,
            (int)(maior.y * escalaInversa) + offsetY,
            (int)(maior.width * escalaInversa),
            (int)(maior.height * escalaInversa)
        );
    }

    Rect calcularMediaHistorico() const {
        if (historicoRostos.empty()) {
            return rostoAtual;
        }

        long somaX = 0;
        long somaY = 0;
        long somaW = 0;
        long somaH = 0;

        for (const Rect& r : historicoRostos) {
            somaX += r.x;
            somaY += r.y;
            somaW += r.width;
            somaH += r.height;
        }

        int n = (int)historicoRostos.size();
        return Rect(
            (int)(somaX / n),
            (int)(somaY / n),
            (int)(somaW / n),
            (int)(somaH / n)
        );
    }

    Rect calcularJanelaBusca(const Size& tamanhoTela) const {
        int margemX = rostoAtual.width / 2;
        int margemY = rostoAtual.height / 2;

        int x1 = max(0, rostoAtual.x - margemX);
        int y1 = max(0, rostoAtual.y - margemY);
        int x2 = min(tamanhoTela.width, rostoAtual.x + rostoAtual.width + margemX);
        int y2 = min(tamanhoTela.height, rostoAtual.y + rostoAtual.height + margemY);

        return Rect(x1, y1, x2 - x1, y2 - y1);
    }

    // Roda o classificador em uma imagem: o quadro inteiro ou um recorte
    vector<Rect> classificar(const Mat& imagem) {
        vector<Rect> rostos;
        classificador.detectMultiScale(prepararImagem(imagem), rostos, 1.1, 4, 0, Size(30, 30));
        return rostos;
    }

    // Procura perto do ultimo rosto e, se nao achar, no quadro inteiro.
    // canto recebe a posicao da regiao em que a busca foi feita
    vector<Rect> procurarRostos(const Mat& quadro, Point& canto) {
        vector<Rect> rostos;

        // A cada 15 quadros olha a tela toda, para achar um rosto maior
        if (rostoDetectado && contadorQuadros % 15 != 0) {
            Rect janela = calcularJanelaBusca(quadro.size());
            if (janela.width > 60 && janela.height > 60) {
                rostos = classificar(quadro(janela));
                canto = Point(janela.x, janela.y);
            }
        }

        if (rostos.empty()) {
            rostos = classificar(quadro);
            canto = Point(0, 0);
        }
        return rostos;
    }

    // Guarda o rosto no historico e usa a media para suavizar o movimento
    void registrarRosto(const Rect& rosto) {
        historicoRostos.push_back(rosto);
        if (historicoRostos.size() > tamanhoHistorico) {
            historicoRostos.pop_front();
        }
        rostoAtual = calcularMediaHistorico();
        rostoDetectado = true;
        quadrosSemRosto = 0;
    }

    // Tolera ate 5 quadros sem rosto antes de considerar que ele sumiu
    void registrarFalha() {
        quadrosSemRosto++;
        if (quadrosSemRosto > 5) {
            rostoDetectado = false;
            historicoRostos.clear();
        }
    }

public:
    DetectorFace(double reducao = 0.5, size_t maxHistorico = 5)
        : rostoDetectado(false),
          quadrosSemRosto(0),
          contadorQuadros(0),
          fatorReducao(reducao),
          tamanhoHistorico(maxHistorico) {}

    bool carregarModelo(const string& caminhoXml) {
        if (!classificador.load(caminhoXml)) {
            cerr << "Erro: nao foi possivel carregar o modelo XML em " << caminhoXml << endl;
            return false;
        }
        return true;
    }

    void detectar(const Mat& quadro) {
        if (quadro.empty()) {
            rostoDetectado = false;
            historicoRostos.clear();
            return;
        }

        contadorQuadros++;
        Point canto;
        vector<Rect> rostos = procurarRostos(quadro, canto);

        if (rostos.empty()) {
            registrarFalha();
        } else {
            registrarRosto(escolherMaiorRosto(rostos, canto.x, canto.y));
        }
    }

    bool temRosto() const {
        return rostoDetectado;
    }

    Rect getRosto() const {
        return rostoAtual;
    }
};