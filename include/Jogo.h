#pragma once

#include <opencv2/opencv.hpp>
#include <iostream>
#include "Configuracao.h"
#include "Camera.h"
#include "DetectorFace.h"
#include "GerenciadorComidas.h"
#include "Placar.h"
#include "Cronometro.h"
#include "GerenciadorRecorde.h"
#include "Som.h"

using namespace std;

class Jogo {
private:
    Configuracao config;
    Camera camera;
    DetectorFace detector;
    GerenciadorComidas gerenciadorComidas;
    Placar placar;
    Cronometro cronometro;
    // Referencia: o recorde pertence ao Menu e continua entre as partidas
    GerenciadorRecorde& recorde;
    Som& somComer;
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
        recorde.verificar(placar.getPontuacao());
        somComer.tocar();
    }

    void atualizar(const cv::Mat& quadro) {
        detector.detectar(quadro);

        // O tempo comeca quando o rosto aparece pela primeira vez
        if (detector.temRosto() && !cronometro.iniciado()) {
            cronometro.iniciar();
        }

        // Tempo esgotado: encerra a partida sem contar mais pontos
        if (cronometro.acabou()) {
            executando = false;
            return;
        }

        cv::Rect areaRosto = detector.temRosto() ? detector.getRosto() : cv::Rect();

        if (detector.temRosto() && gerenciadorComidas.verificarColisao(areaRosto)) {
            somarPonto();
        }

        gerenciadorComidas.atualizar(quadro.cols, quadro.rows, areaRosto);
    }

    // Escreve um texto branco com sombra preta
    void escrever(cv::Mat& quadro, const string& texto, cv::Point posicao) const {
        cv::putText(quadro, texto, posicao + cv::Point(2, 2),
                    cv::FONT_HERSHEY_SIMPLEX, 1.0, cv::Scalar(0, 0, 0), 3);
        cv::putText(quadro, texto, posicao,
                    cv::FONT_HERSHEY_SIMPLEX, 1.0, cv::Scalar(255, 255, 255), 2);
    }

    // Mostra o resultado sobre o video por 3 segundos
    void mostrarResultado(cv::Mat& quadro) const {
        cv::Point centro(quadro.cols / 2 - 130, quadro.rows / 2);
        escrever(quadro, "Fim de jogo!", centro);
        escrever(quadro, "Voce fez " + to_string(placar.getPontuacao()) + " pontos",
                 centro + cv::Point(0, 45));
        cv::imshow("Jogo da Serpente", quadro);
        cv::waitKey(3000);
    }

    // Cada elemento usa o seu proprio desenhar (polimorfismo)
    void desenharElementos(cv::Mat& quadro) {
        vector<ElementoTela*> elementos;
        if (gerenciadorComidas.temComidaAtiva()) {
            elementos.push_back(gerenciadorComidas.getElementoComida());
        }
        elementos.push_back(&placar);

        for (ElementoTela* elemento : elementos) {
            elemento->desenhar(quadro);
        }
    }

    void renderizar(cv::Mat& quadro) {
        if (detector.temRosto()) {
            cv::rectangle(quadro, detector.getRosto(), cv::Scalar(0, 255, 0), 2);
        }

        placar.atualizar(recorde.getRecorde(), cronometro.segundosRestantes(),
                         recorde.isNovoRecorde());
        desenharElementos(quadro);

        cv::imshow("Jogo da Serpente", quadro);
    }

public:
    Jogo(GerenciadorRecorde& gerenciadorRecorde, Som& som, int indiceCamera = 0)
        : camera(indiceCamera),
          detector(0.5),
          gerenciadorComidas(config.larguraComida, config.alturaComida),
          placar(1),
          cronometro(config.duracaoPartidaSegundos),
          recorde(gerenciadorRecorde),
          somComer(som),
          executando(false) {
        // Cada Jogo e uma partida: comeca sem o aviso de novo recorde
        recorde.resetarAviso();
    }

    int getPontuacao() const {
        return placar.getPontuacao();
    }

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

        if (cronometro.acabou()) {
            mostrarResultado(quadro);
        }

        encerrar();
    }

    void encerrar() {
        camera.fechar();
        cv::destroyAllWindows();
    }
};