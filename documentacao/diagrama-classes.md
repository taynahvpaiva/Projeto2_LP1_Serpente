# Diagrama de Classes — Jogo da Serpente

```mermaid
classDiagram
    direction TB

    class Configuracao {
        <<struct>>
        +int larguraComida
        +int alturaComida
        +int duracaoPartidaSegundos
        +string caminhoModeloFace
        +string arquivoRecorde
    }

    class ElementoTela {
        <<abstract>>
        #cv::Rect area
        +ElementoTela()
        +virtual ~ElementoTela()
        +virtual void desenhar(cv::Mat& quadro)*
        +void setPosicao(int x, int y)
        +cv::Rect getArea() const
    }

    class Comida {
        -cv::Mat imagem
        -cv::Scalar corProvisoria
        +Comida()
        +bool carregarImagem(string caminho)
        +void redimensionar(int largura, int altura)
        +void setCorProvisoria(cv::Scalar cor)
        +void desenhar(cv::Mat& quadro) override
    }

    class Placar {
        -int pontos
        -int recorde
        -int segundosRestantes
        -bool novoRecorde
        +Placar()
        +void atualizar(int pontos, int recorde, int tempo, bool novoRecorde)
        +void desenhar(cv::Mat& quadro) override
    }

    class Som {
        <<abstract>>
        #string caminhoArquivo
        +Som(string caminho)
        +virtual ~Som()
        +virtual void tocar()*
    }

    class SomWindows {
        +SomWindows(string caminho)
        +void tocar() override
    }

    class SomMac {
        +SomMac(string caminho)
        +void tocar() override
    }

    class Camera {
        -cv::VideoCapture captura
        -int indiceCamera
        +Camera(int indice = 0)
        +~Camera()
        +bool abrir()
        +bool capturarQuadro(cv::Mat& quadro)
        +void espelhar(cv::Mat& quadro)
        +void fechar()
    }

    class DetectorFace {
        -cv::xobjdetect::CascadeClassifier classificador
        -std::list~cv::Rect~ historicoRostos
        -cv::Rect rostoAtual
        -bool rostoDetectado
        -int quadrosSemRosto
        -double fatorReducao
        +DetectorFace()
        +bool carregarModelo(string caminhoXml)
        +cv::Mat prepararImagem(const cv::Mat& quadro)
        +void detectar(const cv::Mat& quadro)
        +cv::Rect escolherMaiorRosto(const std::vector~cv::Rect~& rostos)
        +bool temRosto() const
        +cv::Rect getRosto() const
    }

    class GerenciadorComidas {
        -std::vector~Comida~ comidas
        -int indiceAtual
        -int indiceAnterior
        -cv::RNG geradorAleatorio
        +GerenciadorComidas()
        +void adicionarComida(const Comida& comida)
        +void sortearNovaComida(int larguraTela, int alturaTela, cv::Rect rosto)
        +bool estaSobreRosto(cv::Rect areaComida, cv::Rect rosto) const
        +Comida* getComidaAtual()
    }

    class Cronometro {
        -int64 ticksInicio
        -int duracaoSegundos
        +Cronometro(int duracao = 60)
        +void iniciar()
        +int segundosRestantes() const
        +bool acabou() const
    }

    class GerenciadorRecorde {
        -string caminhoArquivo
        -int recordeAtual
        -bool bateuRecordeNaPartida
        +GerenciadorRecorde(string caminho)
        +void carregar()
        +void verificar(int pontos)
        +void salvar()
        +int getRecorde() const
        +bool isNovoRecorde() const
        +void resetarAviso()
    }

    class Jogo {
        -Configuracao config
        -Camera camera
        -DetectorFace detector
        -GerenciadorComidas gerenciadorComidas
        -Cronometro cronometro
        -GerenciadorRecorde* gerenciadorRecorde
        -Placar placar
        -Som* somComer
        -std::vector~ElementoTela*~ elementosTela
        -int pontuacao
        +Jogo(Configuracao cfg, GerenciadorRecorde* rec, Som* som)
        +~Jogo()
        +void inicializar()
        +int executarPartida()
        +bool verificarColisao(cv::Rect rosto, cv::Rect comida) const
        +void somarPonto()
    }

    class Menu {
        -Configuracao config
        -GerenciadorRecorde gerenciadorRecorde
        -Som* somComer
        +Menu()
        +~Menu()
        +void exibir()
        +int lerOpcao()
        +void iniciarJogo()
        +void mostrarRecorde()
    }

    ElementoTela <|-- Comida : herda
    ElementoTela <|-- Placar : herda
    Som <|-- SomWindows : herda
    Som <|-- SomMac : herda

    Menu *-- Configuracao : possui
    Menu *-- GerenciadorRecorde : possui
    Menu o-- Som : gerencia

    Jogo *-- Camera : compoe
    Jogo *-- DetectorFace : compoe
    Jogo *-- GerenciadorComidas : compoe
    Jogo *-- Cronometro : compoe
    Jogo *-- Placar : compoe
    Jogo o-- ElementoTela : desenha (polimorfismo)
    Jogo o-- GerenciadorRecorde : atualiza
    Jogo o-- Som : toca em thread
    Jogo ..> Configuracao : usa

    GerenciadorComidas *-- Comida : armazena (vector)
```