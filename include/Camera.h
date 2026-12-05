#pragma once

#include <opencv2/opencv.hpp>
#include <iostream>

using namespace std;

class Camera {
private:
    cv::VideoCapture captura;
    int indiceCamera;

public:
    Camera(int indice = 0) : indiceCamera(indice) {}

    ~Camera() {
        fechar();
    }

    bool abrir() {
        captura.open(indiceCamera);
        if (!captura.isOpened()) {
            cerr << "Erro: nao foi possivel abrir a webcam no indice " << indiceCamera << endl;
            return false;
        }
        return true;
    }

    bool capturarQuadro(cv::Mat& quadro) {
        if (!captura.isOpened()) {
            return false;
        }
        captura >> quadro;
        return !quadro.empty();
    }

    void espelhar(cv::Mat& quadro) {
        if (!quadro.empty()) {
            cv::flip(quadro, quadro, 1);
        }
    }

    void fechar() {
        if (captura.isOpened()) {
            captura.release();
        }
    }
};