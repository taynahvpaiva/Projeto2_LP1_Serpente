#pragma once

#include <opencv2/opencv.hpp>
#include <iostream>
#include "Configuracao.h"
#include "Camera.h"
#include "DetectorFace.h"
#include "GerenciadorComidas.h"
#include "Placar.h"

using namespace std;

class Jogo {
private:
    Configuracao config;
    Camera camera;
    DetectorFace detector;
    GerenciadorComidas gerenciadorComidas;
    Placar placar;
    bool executando;

    void processarEntrada() {
        int tecla = cv::waitKey(1);
        if (tecla == 27) {
            executando = false;
        }
    }

    // Registra as fotos que substituem os circulos provisorios
    void carregarComidas() {
        gerenciadorComidas.adicionarComida("imagens/maca.png");
        gerenciadorComidas.adicionarComida("imagens/banana.png");
        gerenciadorComidas.adicionarComida("imagens/morango.png");
        gerenciadorComidas.adicionarComida("imagens/hamburguer.png");
        gerenciadorComidas.adicionarComida("imagens/pizza.png");
    }

    void somarPonto() {
        placar.adicionarPontos();
    }

    void atualizar(const cv::Mat& quadro) {
        detector.detectar(quadro);

        cv::Rect areaRosto = detector.temRosto() ? detector.getRosto() : cv::Rect();

        if (detector.temRosto() && gerenciadorComidas.verificarColisao(areaRosto)) {
            somarPonto();
        }

        gerenciadorComidas.atualizar(quadro.cols, quadro.rows, areaRosto);
    }

    void renderizar(cv::Mat& quadro) {
        if (detector.temRosto()) {
            cv::rectangle(quadro, detector.getRosto(), cv::Scalar(0, 255, 0), 2);
        }

        gerenciadorComidas.desenhar(quadro);
        placar.desenhar(quadro);

        cv::imshow("Jogo da Serpente", quadro);
    }

public:
    Jogo(int indiceCamera = 0)
        : camera(indiceCamera),
          detector(0.5),
          gerenciadorComidas(config.larguraComida, config.alturaComida),
          placar(1),
          executando(false) {}

    bool inicializar() {
        if (!camera.abrir()) {
            return false;
        }

        if (!detector.carregarModelo(config.caminhoModeloFace)) {
            camera.fechar();
            return false;
        }

        carregarComidas();
        return true;
    }

    void executar() {
        if (!inicializar()) {
            return;
        }

        executando = true;
        cv::Mat quadro;

        while (executando) {
            if (!camera.capturarQuadro(quadro)) {
                cerr << "Erro: quadro vazio capturado." << endl;
                break;
            }

            camera.espelhar(quadro);
            atualizar(quadro);
            renderizar(quadro);
            processarEntrada();
        }

        encerrar();
    }

    void encerrar() {
        camera.fechar();
        cv::destroyAllWindows();
    }
};