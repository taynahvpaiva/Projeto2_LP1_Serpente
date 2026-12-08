#pragma once

#include <opencv2/opencv.hpp>

using namespace std;
using namespace cv;

class Cronometro {
private:
    int duracao;
    int64 inicio;
    bool contando;

    // Segundos passados desde o inicio, medidos pelo relogio do OpenCV
    double segundosPassados() const {
        return (getTickCount() - inicio) / getTickFrequency();
    }

public:
    Cronometro(int segundos = 60) : duracao(segundos), inicio(0), contando(false) {}

    // Comeca a contagem regressiva
    void iniciar() {
        inicio = getTickCount();
        contando = true;
    }

    bool iniciado() const {
        return contando;
    }

    // Tempo que falta; antes de iniciar, e a duracao total
    int segundosRestantes() const {
        if (!contando) {
            return duracao;
        }
        // Desconta apenas os segundos completos
        int restante = duracao - (int)segundosPassados();
        if (restante < 0) {
            restante = 0;
        }
        return restante;
    }

    bool acabou() const {
        return contando && segundosRestantes() == 0;
    }
};
