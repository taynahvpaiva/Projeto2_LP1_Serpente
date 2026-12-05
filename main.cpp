#include <opencv2/opencv.hpp>
#include <iostream>
#include "include/Camera.h"
#include "include/DetectorFace.h"
#include "include/Configuracao.h"
#include "include/GerenciadorComidas.h"
#include "include/Placar.h"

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
    Placar placar(10);

    cv::Mat quadro;
    while (true) {
        if (!camera.capturarQuadro(quadro)) {
            cerr << "Erro: quadro vazio capturado." << endl;
            break;
        }

        camera.espelhar(quadro);
        detector.detectar(quadro);

        cv::Rect areaRosto = detector.temRosto() ? detector.getRosto() : cv::Rect();

        if (detector.temRosto() && gerenciador.verificarColisao(areaRosto)) {
            placar.adicionarPontos();
        }

        gerenciador.atualizar(quadro.cols, quadro.rows, areaRosto);

        if (detector.temRosto()) {
            cv::rectangle(quadro, areaRosto, cv::Scalar(0, 255, 0), 2);
        }

        gerenciador.desenhar(quadro);
        placar.desenhar(quadro);

        cv::imshow("Jogo da Serpente", quadro);

        if (cv::waitKey(1) == 27) {
            break;
        }
    }

    camera.fechar();
    cv::destroyAllWindows();
    return 0;
}