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
        for (const auto& r : rostos) {
            if (r.area() > maior.area()) {
                maior = r;
            }
        }
        double escalaInversa = 1.0 / fatorReducao;
        return Rect(
            static_cast<int>(maior.x * escalaInversa) + offsetX,
            static_cast<int>(maior.y * escalaInversa) + offsetY,
            static_cast<int>(maior.width * escalaInversa),
            static_cast<int>(maior.height * escalaInversa)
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

        for (const auto& r : historicoRostos) {
            somaX += r.x;
            somaY += r.y;
            somaW += r.width;
            somaH += r.height;
        }

        int n = static_cast<int>(historicoRostos.size());
        return Rect(
            static_cast<int>(somaX / n),
            static_cast<int>(somaY / n),
            static_cast<int>(somaW / n),
            static_cast<int>(somaH / n)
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
        vector<Rect> rostos;
        int offsetX = 0;
        int offsetY = 0;

        bool usarJanelaLocal = rostoDetectado && (contadorQuadros % 15 != 0);

        if (usarJanelaLocal) {
            Rect roi = calcularJanelaBusca(quadro.size());
            if (roi.width > 60 && roi.height > 60) {
                Mat recorte = quadro(roi);
                Mat processada = prepararImagem(recorte);
                classificador.detectMultiScale(processada, rostos, 1.1, 4, 0, Size(30, 30));
                offsetX = roi.x;
                offsetY = roi.y;
            }
        }

        if (rostos.empty()) {
            Mat processada = prepararImagem(quadro);
            classificador.detectMultiScale(processada, rostos, 1.1, 4, 0, Size(30, 30));
            offsetX = 0;
            offsetY = 0;
        }

        if (!rostos.empty()) {
            Rect detectado = escolherMaiorRosto(rostos, offsetX, offsetY);
            historicoRostos.push_back(detectado);
            if (historicoRostos.size() > tamanhoHistorico) {
                historicoRostos.pop_front();
            }
            rostoAtual = calcularMediaHistorico();
            rostoDetectado = true;
            quadrosSemRosto = 0;
        } else {
            quadrosSemRosto++;
            if (quadrosSemRosto > 5) {
                rostoDetectado = false;
                historicoRostos.clear();
            }
        }
    }

    bool temRosto() const {
        return rostoDetectado;
    }

    Rect getRosto() const {
        return rostoAtual;
    }
};