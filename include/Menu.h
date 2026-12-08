#pragma once

#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>

// Escolhe, na compilacao, a classe de som do sistema.
// Vem antes do Jogo.h: o windows.h conflita com "using namespace cv"
#ifdef _WIN32
#include "SomWindows.h"
typedef SomWindows SomSistema;
#elif defined(__APPLE__)
#include "SomMac.h"
typedef SomMac SomSistema;
#else
#error "Som implementado apenas para Windows e macOS"
#endif

#include "Jogo.h"

using namespace std;
using namespace cv;

class Menu {
private:
    int indiceCamera;
    bool ativo;
    Configuracao config;
    GerenciadorRecorde recorde;
    SomSistema somComer;

    // Mostra as opcoes no terminal
    void exibir() const {
        cout << "\n=== JOGO DA SERPENTE ===" << endl;
        cout << "1 - Jogar" << endl;
        cout << "2 - Ver recorde" << endl;
        cout << "3 - Sair" << endl;
        cout << "Digite a opcao e aperte Enter: ";
    }

    // Tira espacos do inicio e do fim do texto digitado
    string removerEspacos(const string& texto) const {
        size_t inicio = texto.find_first_not_of(" \t\r");
        if (inicio == string::npos) {
            return "";
        }
        size_t fim = texto.find_last_not_of(" \t\r");
        return texto.substr(inicio, fim - inicio + 1);
    }

    // Converte o texto em 1, 2 ou 3; qualquer outra coisa vira 0 (invalida)
    int converterOpcao(const string& texto) const {
        if (texto == "1") return 1;
        if (texto == "2") return 2;
        if (texto == "3") return 3;
        return 0;
    }

    // Le a linha inteira como texto, para que letras nao travem a entrada
    int lerOpcao() const {
        string linha;
        if (!getline(cin, linha)) {
            // Entrada encerrada: sai para o menu nao repetir para sempre
            return 3;
        }
        return converterOpcao(removerEspacos(linha));
    }

    // Executa uma partida e volta para o menu quando ela termina
    void iniciarJogo() {
        cout << "\nIniciando partida. Na janela do jogo, aperte ESC para sair antes do fim." << endl;

        // Um Jogo novo a cada partida: placar, comidas e deteccao comecam zerados
        Jogo jogo(recorde, somComer, indiceCamera);
        jogo.executar();

        // Da ao OpenCV a chance de fechar a janela antes de o menu esperar a entrada
        waitKey(1);
        cout << "Partida encerrada. Pontos: " << jogo.getPontuacao() << endl;
    }

    // Mostra a maior pontuacao salva
    void mostrarRecorde() const {
        cout << "\nRecorde: " << recorde.getRecorde() << " pontos" << endl;
    }

    void sair() {
        cout << "\nAte a proxima!" << endl;
        ativo = false;
    }

    // Chama a acao correspondente a opcao escolhida
    void executarOpcao(int opcao) {
        switch (opcao) {
            case 1:
                iniciarJogo();
                break;
            case 2:
                mostrarRecorde();
                break;
            case 3:
                sair();
                break;
            default:
                cout << "\nOpcao invalida. Digite 1, 2 ou 3." << endl;
        }
    }

public:
    Menu(int indice = 0)
        : indiceCamera(indice), ativo(false), recorde(config.arquivoRecorde),
          somComer(config.arquivoSomComer) {
        // Semente do sorteio, definida uma vez: muda a cada execucao
        theRNG().state = getTickCount();
    }

    // Repete o menu ate o usuario escolher Sair
    void executar() {
        ativo = true;
        while (ativo) {
            exibir();
            executarOpcao(lerOpcao());
        }
    }
};
