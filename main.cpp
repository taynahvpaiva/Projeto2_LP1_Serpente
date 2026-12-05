#include <opencv2/opencv.hpp>
#include <iostream>
#include "include/Camera.h"
#include "include/DetectorFace.h"
#include "include/Configuracao.h"
#include "include/Comida.h"

using namespace std;

int main() {
    Configuracao config;

    Camera camera(0);
    if (!camera.abrir()) {
        return -1;
    }

    DetectorFace detector(0.5);
    if (!detector.carregarModelo(config.caminhoModeloFace)) {
        return -1;
    }

    Comida comida(config.larguraComida, config.alturaComida, cv::Scalar(0, 0, 255));
    comida.setPosicao(200, 150);

    cv::Mat quadro;
    while (true) {
        if (!camera.capturarQuadro(quadro)) {
            cerr << "Erro: quadro vazio capturado." << endl;
            break;
        }

        camera.espelhar(quadro);
        detector.detectar(quadro);

        if (detector.temRosto()) {
            cv::rectangle(quadro, detector.getRosto(), cv::Scalar(0, 255, 0), 2);
        }

        comida.desenhar(quadro);

        cv::imshow("Jogo da Serpente", quadro);

        if (cv::waitKey(1) == 27) {
            break;
        }
    }

    camera.fechar();
    cv::destroyAllWindows();
    return 0;
}