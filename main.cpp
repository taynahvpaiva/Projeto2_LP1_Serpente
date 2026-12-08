#include <filesystem>
#include "include/Menu.h"

// Os arquivos do jogo sao procurados a partir da pasta do programa,
// mesmo que ele seja chamado de outro lugar
void usarPastaDoPrograma(const char* caminhoPrograma) {
    filesystem::path pasta = filesystem::path(caminhoPrograma).parent_path();
    error_code erro;
    if (filesystem::exists(pasta / "dados", erro)) {
        filesystem::current_path(pasta, erro);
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
