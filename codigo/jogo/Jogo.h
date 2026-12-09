#pragma once

#include <opencv2/opencv.hpp>
#include <iostream>
#include "Configuracao.h"
#include "../camera/Camera.h"
#include "../camera/DetectorFace.h"
#include "../comida/GerenciadorComidas.h"
#include "../pontuacao/Placar.h"
#include "Cronometro.h"
#include "../pontuacao/GerenciadorRecorde.h"
#include "../som/Som.h"

using namespace std;
using namespace cv;

class Jogo {
private:
    Configuracao config;
    Camera camera;
    DetectorFace detector;
    GerenciadorComidas gerenciadorComidas;
    Placar placar;
    Cronometro cronometro;
    //Referencia: o recorde e do Menu e continua entre as partidas
    GerenciadorRecorde& recorde;
    Som& somComer;
    bool executando;

    //Verdadeiro se o usuario fechou a janela no botao X
    bool janelaFechada() const {
        //No Windows a consulta lanca excecao se a janela nao existe mais;
        //no macOS ela responde 0
        try {
            return getWindowProperty("Jogo da Serpente", WND_PROP_VISIBLE) == 0;
        } catch (const Exception&) {
            return true;
        }
    }

    //ESC ou o botao X acabam com a partida
    void processarEntrada() {
        int tecla = waitKey(1);
        if (tecla == 27 || janelaFechada()) {
            executando = false;
        }
    }

    //Cadastra as fotos que entram no lugar dos circulos provisorios
    void carregarComidas() {
        gerenciadorComidas.adicionarComida("recursos/imagens/maca.png");
        gerenciadorComidas.adicionarComida("recursos/imagens/banana.png");
        gerenciadorComidas.adicionarComida("recursos/imagens/morango.png");
        gerenciadorComidas.adicionarComida("recursos/imagens/hamburguer.png");
        gerenciadorComidas.adicionarComida("recursos/imagens/pizza.png");
    }

    void somarPonto() {
        placar.adicionarPontos();
        recorde.verificar(placar.getPontuacao());
        somComer.tocar();
    }

    void atualizar(const Mat& quadro) {
        detector.detectar(quadro);

        //O tempo so comeca quando o rosto aparece pela primeira vez
        if (detector.temRosto() && !cronometro.iniciado()) {
            cronometro.iniciar();
        }

        //Acabou o tempo: encerra a partida sem contar mais pontos
        if (cronometro.acabou()) {
            executando = false;
            return;
        }

        //Sem rosto nao tem ponto, e a nova comida espera a deteccao
        if (!detector.temRosto()) {
            return;
        }

        Rect areaRosto = detector.getRosto();
        if (gerenciadorComidas.verificarColisao(areaRosto)) {
            somarPonto();
        }
        gerenciadorComidas.atualizar(quadro.cols, quadro.rows, areaRosto);
    }

    //Escreve um texto branco com sombra preta
    void escrever(Mat& quadro, const string& texto, Point posicao) const {
        putText(quadro, texto, posicao + Point(2, 2),
                FONT_HERSHEY_SIMPLEX, 1.0, Scalar(0, 0, 0), 3);
        putText(quadro, texto, posicao,
                FONT_HERSHEY_SIMPLEX, 1.0, Scalar(255, 255, 255), 2);
    }

    //Mostra o resultado em cima do video por 3 segundos
    void mostrarResultado(Mat& quadro) const {
        Point centro(quadro.cols / 2 - 130, quadro.rows / 2);
        escrever(quadro, "Fim de jogo!", centro);
        escrever(quadro, "Voce fez " + to_string(placar.getPontuacao()) + " pontos",
                 centro + Point(0, 45));
        imshow("Jogo da Serpente", quadro);
        waitKey(3000);
    }

    //Cada elemento usa o proprio desenhar (polimorfismo)
    void desenharElementos(Mat& quadro) {
        vector<ElementoTela*> elementos;
        if (gerenciadorComidas.temComidaAtiva()) {
            elementos.push_back(gerenciadorComidas.getElementoComida());
        }
        elementos.push_back(&placar);

        for (ElementoTela* elemento : elementos) {
            elemento->desenhar(quadro);
        }
    }

    void renderizar(Mat& quadro) {
        if (detector.temRosto()) {
            rectangle(quadro, detector.getRosto(), Scalar(0, 255, 0), 2);
        }

        placar.atualizar(recorde.getRecorde(), cronometro.segundosRestantes(),
                         recorde.isNovoRecorde());
        desenharElementos(quadro);

        imshow("Jogo da Serpente", quadro);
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
        //Cada Jogo e uma partida: comeca sem o aviso de novo recorde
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

        //Cria a janela ja em tela cheia; o imshow so troca a imagem dela
        namedWindow("Jogo da Serpente", WINDOW_NORMAL);
        setWindowProperty("Jogo da Serpente", WND_PROP_FULLSCREEN, WINDOW_FULLSCREEN);

        executando = true;
        Mat quadro;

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
        destroyAllWindows();
    }
};