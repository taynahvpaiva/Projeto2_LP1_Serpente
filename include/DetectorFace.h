#pragma once

#include <opencv2/opencv.hpp>
#include <opencv2/xobjdetect.hpp>
#include <vector>
#include <list>
#include <string>
#include <iostream>
#include <algorithm>

using namespace std;

class DetectorFace {
private:
    cv::CascadeClassifier classificador;
    list<cv::Rect> historicoRostos;
    cv::Rect rostoAtual;
    bool rostoDetectado;
    int quadrosSemRosto;
    int contadorQuadros;
    double fatorReducao;
    size_t tamanhoHistorico;

    cv::Mat prepararImagem(const cv::Mat& quadro) {
        cv::Mat cinza, reduzida;
        cv::cvtColor(quadro, cinza, cv::COLOR_BGR2GRAY);
        cv::resize(cinza, reduzida, cv::Size(), fatorReducao, fatorReducao, cv::INTER_LINEAR);
        cv::equalizeHist(reduzida, reduzida);
        return reduzida;
    }

    cv::Rect escolherMaiorRosto(const vector<cv::Rect>& rostos, int offsetX = 0, int offsetY = 0) {
        cv::Rect maior(0, 0, 0, 0);
        for (const auto& r : rostos) {
            if (r.area() > maior.area()) {
                maior = r;
            }
        }
        double escalaInversa = 1.0 / fatorReducao;
        return cv::Rect(
            static_cast<int>(maior.x * escalaInversa) + offsetX,
            static_cast<int>(maior.y * escalaInversa) + offsetY,
            static_cast<int>(maior.width * escalaInversa),
            static_cast<int>(maior.height * escalaInversa)
        );
    }

    cv::Rect calcularMediaHistorico() const {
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
        return cv::Rect(
            static_cast<int>(somaX / n),
            static_cast<int>(somaY / n),
            static_cast<int>(somaW / n),
            static_cast<int>(somaH / n)
        );
    }

    cv::Rect calcularJanelaBusca(const cv::Size& tamanhoTela) const {
        int margemX = rostoAtual.width / 2;
        int margemY = rostoAtual.height / 2;

        int x1 = max(0, rostoAtual.x - margemX);
        int y1 = max(0, rostoAtual.y - margemY);
        int x2 = min(tamanhoTela.width, rostoAtual.x + rostoAtual.width + margemX);
        int y2 = min(tamanhoTela.height, rostoAtual.y + rostoAtual.height + margemY);

        return cv::Rect(x1, y1, x2 - x1, y2 - y1);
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

    void detectar(const cv::Mat& quadro) {
        if (quadro.empty()) {
            rostoDetectado = false;
            historicoRostos.clear();
            return;
        }

        contadorQuadros++;
        vector<cv::Rect> rostos;
        int offsetX = 0;
        int offsetY = 0;

        bool usarJanelaLocal = rostoDetectado && (contadorQuadros % 15 != 0);

        if (usarJanelaLocal) {
            cv::Rect roi = calcularJanelaBusca(quadro.size());
            if (roi.width > 60 && roi.height > 60) {
                cv::Mat recorte = quadro(roi);
                cv::Mat processada = prepararImagem(recorte);
                classificador.detectMultiScale(processada, rostos, 1.1, 4, 0, cv::Size(30, 30));
                offsetX = roi.x;
                offsetY = roi.y;
            }
        }

        if (rostos.empty()) {
            cv::Mat processada = prepararImagem(quadro);
            classificador.detectMultiScale(processada, rostos, 1.1, 4, 0, cv::Size(30, 30));
            offsetX = 0;
            offsetY = 0;
        }

        if (!rostos.empty()) {
            cv::Rect detectado = escolherMaiorRosto(rostos, offsetX, offsetY);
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

    cv::Rect getRosto() const {
        return rostoAtual;
    }
};