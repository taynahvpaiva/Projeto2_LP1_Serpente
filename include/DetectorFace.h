#pragma once

#include <opencv2/opencv.hpp>
#include <opencv2/xobjdetect.hpp>
#include <vector>
#include <list>
#include <string>
#include <iostream>

using namespace std;

class DetectorFace {
private:
    cv::CascadeClassifier classificador;
    list<cv::Rect> historicoRostos;
    cv::Rect rostoAtual;
    bool rostoDetectado;
    int quadrosSemRosto;
    double fatorReducao;

public:
    DetectorFace(double reducao = 0.5)
        : rostoDetectado(false), quadrosSemRosto(0), fatorReducao(reducao) {}

    bool carregarModelo(const string& caminhoXml) {
        if (!classificador.load(caminhoXml)) {
            cerr << "Erro: nao foi possivel carregar o modelo XML em " << caminhoXml << endl;
            return false;
        }
        return true;
    }

    cv::Mat prepararImagem(const cv::Mat& quadro) {
        cv::Mat cinza, reduzida;
        cv::cvtColor(quadro, cinza, cv::COLOR_BGR2GRAY);
        cv::resize(cinza, reduzida, cv::Size(), fatorReducao, fatorReducao, cv::INTER_LINEAR);
        cv::equalizeHist(reduzida, reduzida);
        return reduzida;
    }

    cv::Rect escolherMaiorRosto(const vector<cv::Rect>& rostos) {
        cv::Rect maior(0, 0, 0, 0);
        for (const auto& r : rostos) {
            if (r.area() > maior.area()) {
                maior = r;
            }
        }
        double escalaInversa = 1.0 / fatorReducao;
        return cv::Rect(
            static_cast<int>(maior.x * escalaInversa),
            static_cast<int>(maior.y * escalaInversa),
            static_cast<int>(maior.width * escalaInversa),
            static_cast<int>(maior.height * escalaInversa)
        );
    }

    void detectar(const cv::Mat& quadro) {
        if (quadro.empty()) {
            rostoDetectado = false;
            return;
        }

        cv::Mat processada = prepararImagem(quadro);
        vector<cv::Rect> rostos;
        classificador.detectMultiScale(processada, rostos, 1.1, 4, 0, cv::Size(30, 30));

        if (!rostos.empty()) {
            rostoAtual = escolherMaiorRosto(rostos);
            rostoDetectado = true;
            quadrosSemRosto = 0;
        } else {
            quadrosSemRosto++;
            if (quadrosSemRosto > 5) {
                rostoDetectado = false;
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