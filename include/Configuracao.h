#pragma once

#include <string>

using namespace std;

struct Configuracao {
    int larguraComida = 80;
    int alturaComida = 80;
    int duracaoPartidaSegundos = 60;
    string caminhoModeloFace = "dados/haarcascade_frontalface_default.xml";
    string arquivoRecorde = "dados/recorde.txt";
    string arquivoSomComer = "assets/audio/comer.wav";
};