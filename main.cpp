#include <fstream>
#include <string>
#include <unistd.h>  //chdir: troca a pasta de trabalho
#include "codigo/jogo/Menu.h"

//Procura os arquivos do jogo na pasta do programa,
//mesmo que ele seja aberto de outro lugar
void usarPastaDoPrograma(const string& caminhoPrograma) {
    //A pasta e tudo que vem antes da ultima barra
    size_t barra = caminhoPrograma.find_last_of("/\\");
    if (barra == string::npos) {
        return;
    }
    string pasta = caminhoPrograma.substr(0, barra);

    //So troca de pasta se os arquivos do jogo estiverem la
    Configuracao config;
    ifstream modelo(pasta + "/" + config.caminhoModeloFace);
    if (modelo && chdir(pasta.c_str()) != 0) {
        cerr << "Erro: nao foi possivel abrir a pasta " << pasta << endl;
    }
}

int main(int argc, char* argv[]) {
    if (argc > 0) {
        usarPastaDoPrograma(argv[0]);
    }

    Menu menu(0);
    menu.executar();
    return 0;
}
