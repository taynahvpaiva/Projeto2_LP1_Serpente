# Projeto2_LP1_Serpente. 
## Arquitetura e Guia de Uso das Classes (Módulo Base)

Todas as classes estão implementadas em formato *header-only* dentro de `include/` e utilizam caminhos relativos com `/` para compatibilidade entre macOS e Windows.

### Estrutura de Arquivos

* `include/Configuracao.h`: `struct` com os parâmetros globais do jogo (`larguraComida = 80`, `alturaComida = 80`, `duracaoPartidaSegundos = 60`, `caminhoModeloFace = "dados/haarcascade_frontalface_default.xml"`, `arquivoRecorde = "dados/recorde.txt"`).
* `include/Camera.h`: gerencia a webcam (`abrir()`, `capturarQuadro()`, `espelhar()`, `fechar()`).
* `include/DetectorFace.h`: detecta o maior rosto no quadro usando Haar Cascade, aplica suavização por média móvel (`list<cv::Rect>`) e mantém a posição por até 5 quadros em caso de perda temporária (`carregarModelo()`, `detectar()`, `temRosto()`, `getRosto()`).
* `include/ElementoTela.h`: classe base abstrata com `cv::Rect area`, `setPosicao(int x, int y)`, `getArea()` e o método virtual puro `desenhar(cv::Mat& quadro)`.
* `include/Comida.h`: herda de `ElementoTela`; carrega a imagem mantendo o canal alfa (`carregarImagem()`) e desenha o elemento na tela (`desenhar()`).
* `include/GerenciadorComidas.h`: controla uma comida ativa por vez, sorteia posições fora da área do rosto (`atualizar()`), verifica colisões (`verificarColisao()`) e permite registrar caminhos de sprites (`adicionarImagem("imagens/maca.png")`).
* `include/Placar.h`: herda de `ElementoTela`; controla e exibe a pontuação atual (`adicionarPontos()`, `reiniciar()`, `getPontuacao()`, `desenhar()`).
* `include/Jogo.h`: orquestra o loop principal, câmera, detecção facial, comidas e placar (`inicializar()`, `executar()`, `encerrar()`).

### Como Integrar Novas Funcionalidades (Sprites, Som, Tempo e Recorde)

1. **Adicionar imagens PNG das comidas (`Jogo.h` / `GerenciadorComidas.h`):**
   No construtor ou em `Jogo::inicializar()`, registre os sprites usando caminhos relativos:
   ```cpp
   gerenciadorComidas.adicionarImagem("imagens/maca.png");