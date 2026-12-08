#pragma once

#include <spawn.h>
#include <sys/wait.h>

#include <iostream>
#include <string>
#include <thread>
#include "Som.h"

using namespace std;

// Variaveis de ambiente do programa, repassadas ao afplay
extern char** environ;

class SomMac : public Som {
private:
    // Roda na thread. Recebe uma copia do caminho, sem depender do objeto
    static void reproduzir(string caminho) {
        // O caminho vai como argumento separado, sem passar por um terminal,
        // entao espacos e caracteres especiais nao causam problema
        char programa[] = "afplay";
        char* argumentos[] = {programa, &caminho[0], NULL};
        pid_t processo;

        if (posix_spawn(&processo, "/usr/bin/afplay", NULL, NULL, argumentos, environ) != 0) {
            cerr << "Erro: nao foi possivel tocar o som em " << caminho << endl;
            return;
        }
        // Espera o afplay terminar para nao deixar processos acumulados
        waitpid(processo, NULL, 0);
    }

public:
    SomMac(const string& caminho) : Som(caminho) {}

    // detach: a thread termina sozinha quando o som acaba
    void tocar() override {
        thread(reproduzir, caminhoArquivo).detach();
    }
};
