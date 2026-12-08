# Diagrama de Classes — Jogo da Serpente

```mermaid
classDiagram
    direction TB

    class Menu {
        -int indiceCamera
        -bool ativo
        -Configuracao config
        -GerenciadorRecorde recorde
        -SomSistema somComer
        +Menu(int indice = 0)
        +void executar()
        -void exibir() const
        -string removerEspacos(const string& texto) const
        -int converterOpcao(const string& texto) const
        -int lerOpcao() const
        -void iniciarJogo()
        -void mostrarRecorde() const
        -void sair()
        -void executarOpcao(int opcao)
    }

    class Jogo {
        -Configuracao config
        -Camera camera
        -DetectorFace detector
        -GerenciadorComidas gerenciadorComidas
        -Placar placar
        -Cronometro cronometro
        -GerenciadorRecorde& recorde
        -Som& somComer
        -bool executando
        +Jogo(GerenciadorRecorde& gerenciadorRecorde, Som& som, int indiceCamera = 0)
        +int getPontuacao() const
        +bool inicializar()
        +void executar()
        +void encerrar()
        -bool janelaFechada() const
        -void processarEntrada()
        -void carregarComidas()
        -void somarPonto()
        -void atualizar(const cv::Mat& quadro)
        -void escrever(cv::Mat& quadro, const string& texto, cv::Point posicao) const
        -void mostrarResultado(cv::Mat& quadro) const
        -void desenharElementos(cv::Mat& quadro)
        -void renderizar(cv::Mat& quadro)
    }

    class Configuracao {
        <<struct>>
        +int larguraComida = 80
        +int alturaComida = 80
        +int duracaoPartidaSegundos = 60
        +string caminhoModeloFace = "recursos/modelos/haarcascade_frontalface_default.xml"
        +string arquivoRecorde = "dados/recorde.txt"
        +string arquivoSomComer = "recursos/sons/comer.wav"
        +Configuracao()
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
        -cv::CascadeClassifier classificador
        -list~cv::Rect~ historicoRostos
        -cv::Rect rostoAtual
        -bool rostoDetectado
        -int quadrosSemRosto
        -int contadorQuadros
        -double fatorReducao
        -size_t tamanhoHistorico
        +DetectorFace(double reducao = 0.5, size_t maxHistorico = 5)
        +bool carregarModelo(const string& caminhoXml)
        +void detectar(const cv::Mat& quadro)
        +bool temRosto() const
        +cv::Rect getRosto() const
        -cv::Mat prepararImagem(const cv::Mat& quadro)
        -cv::Rect escolherMaiorRosto(const vector~cv::Rect~& rostos, int offsetX = 0, int offsetY = 0)
        -cv::Rect calcularMediaHistorico() const
        -cv::Rect calcularJanelaBusca(const cv::Size& tamanhoTela) const
        -vector~cv::Rect~ classificar(const cv::Mat& imagem)
        -vector~cv::Rect~ procurarRostos(const cv::Mat& quadro, cv::Point& canto)
        -void registrarRosto(const cv::Rect& rosto)
        -void registrarFalha()
    }

    class GerenciadorComidas {
        -vector~Comida~ comidasDisponiveis
        -Comida comidaAtual
        -int indiceAtual
        -int ultimoIndice
        -bool comidaAtiva
        -int larguraComida
        -int alturaComida
        -int margemTopoPlacar
        -bool usandoCirculos
        +GerenciadorComidas(int largura = 80, int altura = 80, int margemTopo = 60)
        +void adicionarComida(const string& caminhoImagem)
        +bool estaSobreRosto(const cv::Rect& areaComida, const cv::Rect& areaRosto) const
        +void gerarNovaComida(int larguraTela, int alturaTela, const cv::Rect& areaRosto = cv::Rect())
        +void atualizar(int larguraTela, int alturaTela, const cv::Rect& areaRosto = cv::Rect())
        +bool verificarColisao(const cv::Rect& areaRosto)
        +void desenhar(cv::Mat& quadro)
        +void consumirComida()
        +ElementoTela* getElementoComida()
        +bool temComidaAtiva() const
        +cv::Rect getAreaComida() const
        -void inicializarComidasPadrao()
        -cv::Rect calcularAreaNariz(const cv::Rect& rosto) const
        -cv::Rect calcularLimites(int larguraTela, int alturaTela, const cv::Rect& areaRosto) const
        -bool sortearPosicao(const cv::Rect& limites, const cv::Rect& areaRosto, cv::Point& posicao) const
        -int sortearImagem() const
    }

    class sortearDoVetor {
        <<function template>>
        +T sortearDoVetor(const vector~T~& itens)
    }

    class Cronometro {
        -int duracao
        -int64 inicio
        -bool contando
        +Cronometro(int segundos = 60)
        +void iniciar()
        +bool iniciado() const
        +int segundosRestantes() const
        +bool acabou() const
        -double segundosPassados() const
    }

    class GerenciadorRecorde {
        -string caminhoArquivo
        -int recorde
        -int recordeAnterior
        -bool novoRecorde
        +GerenciadorRecorde(const string& caminho)
        +void resetarAviso()
        +void carregar()
        +bool salvar() const
        +void verificar(int pontos)
        +int getRecorde() const
        +bool isNovoRecorde() const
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
        +Comida(int largura = 80, int altura = 80, cv::Scalar cor = cv::Scalar(0, 0, 255))
        +bool carregarImagem(const string& caminho)
        +void redimensionar(int largura, int altura)
        +void setCorProvisoria(cv::Scalar cor)
        +void desenhar(cv::Mat& quadro) override
        -void misturarPixel(const cv::Vec4b& comida, cv::Vec3b& video) const
        -void desenharImagem(cv::Mat& quadro) const
        -void desenharCirculo(cv::Mat& quadro) const
    }

    class Placar {
        -int pontuacao
        -int pontosPorComida
        -int recorde
        -int segundosRestantes
        -bool novoRecorde
        +Placar(int pontosPorItem = 1, int posX = 15, int posY = 25)
        +void adicionarPontos()
        +void adicionarPontos(int valor)
        +void reiniciar()
        +int getPontuacao() const
        +void atualizar(int recordeAtual, int segundos, bool bateuRecorde)
        +void desenhar(cv::Mat& quadro) override
        -int larguraTexto(const string& texto) const
        -void escrever(cv::Mat& quadro, const string& texto, int x, int y, cv::Scalar cor) const
        -void desenharInformacoes(cv::Mat& quadro) const
        -void desenharAviso(cv::Mat& quadro) const
    }

    class Som {
        <<abstract>>
        #string caminhoArquivo
        +Som(const string& caminho)
        +virtual ~Som()
        +virtual void tocar()*
    }

    class SomSistema {
        <<typedef>>
    }

    class SomWindows {
        +SomWindows(const string& caminho)
        +void tocar() override
        -void reproduzir(string caminho)$
    }

    class SomMac {
        +SomMac(const string& caminho)
        +void tocar() override
        -void reproduzir(string caminho)$
    }

    ElementoTela <|-- Comida : herda
    ElementoTela <|-- Placar : herda
    Som <|-- SomWindows : herda
    Som <|-- SomMac : herda

    Menu *-- Configuracao : possui
    Menu *-- GerenciadorRecorde : possui
    Menu *-- SomSistema : possui
    SomSistema ..> SomWindows : no Windows
    SomSistema ..> SomMac : no macOS
    Menu ..> Jogo : cria a cada partida

    Jogo *-- Configuracao : possui
    Jogo *-- Camera : compoe
    Jogo *-- DetectorFace : compoe
    Jogo *-- GerenciadorComidas : compoe
    Jogo *-- Cronometro : compoe
    Jogo *-- Placar : compoe
    Jogo o-- GerenciadorRecorde : atualiza
    Jogo o-- Som : toca em thread
    Jogo ..> ElementoTela : desenha por vector (polimorfismo)

    GerenciadorComidas *-- Comida : armazena (vector)
    GerenciadorComidas ..> sortearDoVetor : usa
    GerenciadorComidas ..> ElementoTela : entrega a comida atual
```

`SomSistema` não é uma classe: é um `typedef` que, na compilação, vira `SomWindows` (Windows) ou `SomMac` (macOS).

No OpenCV, os tipos aparecem com `cv::` para identificar a biblioteca; no código, o `using namespace cv` dispensa o prefixo.
