#include <opencv2/opencv.hpp>
#include <iostream>
#include "include/Camera.h"
#include "include/DetectorFace.h"
#include "include/Configuracao.h"
#include "include/GerenciadorComidas.h"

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

    GerenciadorComidas gerenciador(config.larguraComida, config.alturaComida);

    cv::Mat quadro;
    while (true) {
        if (!camera.capturarQuadro(quadro)) {
            cerr << "Erro: quadro vazio capturado." << endl;
            break;
        }

        camera.espelhar(quadro);
        detector.detectar(quadro);

        cv::Rect areaRosto = detector.temRosto() ? detector.getRosto() : cv::Rect();
        gerenciador.atualizar(quadro.cols, quadro.rows, areaRosto);

        if (detector.temRosto()) {
            cv::rectangle(quadro, detector.getRosto(), cv::Scalar(0, 255, 0), 2);
        }

        gerenciador.desenhar(quadro);

        cv::imshow("Jogo da Serpente", quadro);

        int tecla = cv::waitKey(1);
        if (tecla == 27) {
            break;
        } else if (tecla == 32) {
            gerenciador.consumirComida();
        }
    }

    camera.fechar();
    cv::destroyAllWindows();
    return 0;
}