#pragma once

#include <string>

using namespace std;

// Valores fixos do jogo, reunidos em um lugar so
struct Configuracao {
    int larguraComida;
    int alturaComida;
    int duracaoPartidaSegundos;
    string caminhoModeloFace;
    string arquivoRecorde;
    string arquivoSomComer;

    Configuracao()
        : larguraComida(80),
          alturaComida(80),
          duracaoPartidaSegundos(60),
          caminhoModeloFace("recursos/modelos/haarcascade_frontalface_default.xml"),
          arquivoRecorde("dados/recorde.txt"),
          arquivoSomComer("recursos/sons/comer.wav") {}
};
