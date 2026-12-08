# Jogo da Serpente

Trabalho da disciplina Linguagem de Programação I (2026.2), feito em C++ com OpenCV.

O jogador controla o jogo com o próprio rosto: a webcam mostra a imagem em modo espelho, uma comida aparece na tela e é preciso levar o nariz até ela. O objetivo é comer o máximo possível em 1 minuto.

**Integrantes:** Taynah Viana Paiva e Sofia Diniz

## Funcionalidades

* Menu no terminal: jogar, ver recorde e sair
* Detecção de rosto pela webcam, com a imagem espelhada
* Cinco comidas em imagens com fundo transparente, uma por vez
* Posição sorteada, sempre fora do rosto
* Partida de 60 segundos
* Pontuação, recorde e tempo exibidos sobre o vídeo
* Aviso de novo recorde
* Recorde salvo em arquivo
* Som a cada comida

## Onde está cada requisito

| Requisito | Arquivo | Classe e método |
|---|---|---|
| Menu e execução até o usuário sair | [`Menu.h`](codigo/jogo/Menu.h) | `Menu::executar`, `executarOpcao` |
| Ciclo da partida | [`Jogo.h`](codigo/jogo/Jogo.h) | `Jogo::executar`, `atualizar`, `renderizar` |
| Modo espelho | [`Camera.h`](codigo/camera/Camera.h) | `Camera::espelhar` |
| Detecção do rosto (OpenCV) | [`DetectorFace.h`](codigo/camera/DetectorFace.h) | `DetectorFace::detectar`, `procurarRostos` |
| Imagens transparentes | [`Comida.h`](codigo/comida/Comida.h) | `Comida::carregarImagem`, `misturarPixel` |
| Sorteio de imagem e posição | [`GerenciadorComidas.h`](codigo/comida/GerenciadorComidas.h) | `gerarNovaComida`, `sortearImagem` |
| Comida fora do rosto | [`GerenciadorComidas.h`](codigo/comida/GerenciadorComidas.h) | `sortearPosicao`, `estaSobreRosto` |
| Colisão entre o nariz e a comida | [`GerenciadorComidas.h`](codigo/comida/GerenciadorComidas.h) | `verificarColisao`, `calcularAreaNariz` |
| Cronômetro de 1 minuto | [`Cronometro.h`](codigo/jogo/Cronometro.h) | `segundosRestantes`, `acabou` |
| Pontuação, recorde na tela e aviso | [`Placar.h`](codigo/pontuacao/Placar.h) | `Placar::desenhar`, `desenharAviso` |
| Recorde salvo em arquivo | [`GerenciadorRecorde.h`](codigo/pontuacao/GerenciadorRecorde.h) | `carregar`, `salvar`, `verificar` |
| Som a cada comida | [`Jogo.h`](codigo/jogo/Jogo.h) e [`SomWindows.h`](codigo/som/SomWindows.h) | `Jogo::somarPonto`, `tocar` |

### Conceitos da disciplina

| Conceito | Onde ver |
|---|---|
| Classe abstrata e herança | `ElementoTela` (base de `Comida` e `Placar`) e `Som` (base de `SomWindows` e `SomMac`) |
| Polimorfismo | `Jogo::desenharElementos` |
| Template | `sortearDoVetor`, em `GerenciadorComidas.h` |
| `vector` | Comidas disponíveis, em `GerenciadorComidas` |
| `list` | Últimas posições do rosto, em `DetectorFace` |
| Arquivos | `GerenciadorRecorde` |
| Threads | `SomWindows::tocar` e `SomMac::tocar` |
| Exceções | `Jogo::janelaFechada` |

## Estrutura de pastas

```text
.
├── main.cpp                    Início do programa
├── codigo/                     Classes, cada uma inteira em um arquivo .h
│   ├── jogo/                   Menu e andamento da partida
│   │   ├── Menu.h
│   │   ├── Jogo.h
│   │   ├── Cronometro.h
│   │   ├── Configuracao.h
│   │   └── ElementoTela.h
│   ├── camera/                 Webcam e rosto
│   │   ├── Camera.h
│   │   └── DetectorFace.h
│   ├── comida/                 Imagem, sorteio e colisão
│   │   ├── Comida.h
│   │   └── GerenciadorComidas.h
│   ├── pontuacao/              Placar e recorde
│   │   ├── Placar.h
│   │   └── GerenciadorRecorde.h
│   └── som/                    Som de cada sistema
│       ├── Som.h
│       ├── SomWindows.h
│       └── SomMac.h
├── recursos/                   Arquivos que o jogo carrega
│   ├── imagens/                Comidas (PNG) e créditos
│   ├── sons/                   Som e créditos
│   └── modelos/                Modelo de detecção de rosto
├── dados/                      Onde o recorde é gravado
└── documentacao/               Diagrama de classes
```

## Classes

| Classe | Responsabilidade |
|---|---|
| `Menu` | Mostra o menu, guarda o recorde e o som e cria uma partida por vez |
| `Jogo` | Conduz a partida, ligando câmera, detector, comidas, placar e cronômetro |
| `Configuracao` | `struct` com tamanho das comidas, duração e caminhos dos arquivos |
| `Cronometro` | Contagem regressiva |
| `ElementoTela` | Base abstrata do que é desenhado na tela |
| `Camera` | Abre a webcam, captura e espelha os quadros |
| `DetectorFace` | Encontra o maior rosto e suaviza o movimento |
| `Comida` | Uma comida: carrega o PNG e o mistura ao vídeo |
| `GerenciadorComidas` | Controla a comida da vez: sorteio e colisão |
| `Placar` | Escreve pontos, recorde, tempo e aviso |
| `GerenciadorRecorde` | Lê e grava o recorde |
| `Som`, `SomWindows`, `SomMac` | Tocam o som sem parar o vídeo |

## Diagrama de classes

![Diagrama de classes](documentacao/diagrama-classes.png)

O mesmo diagrama em texto: [documentacao/diagrama-classes.md](documentacao/diagrama-classes.md).

## Como compilar e executar

### O que é preciso

* Webcam
* Compilador C++ (os comandos usam `-std=c++17`)
* OpenCV e `pkg-config`
* Windows ou macOS

### Obter o projeto

```bash
git clone https://github.com/taynahvpaiva/Projeto2_LP1_Serpente.git
cd Projeto2_LP1_Serpente
```

### Windows (MSYS2)

Testado com OpenCV 5.0.0 e g++ 16.2.0.

1. Instale o [MSYS2](https://www.msys2.org/).
2. No terminal **MSYS2 MINGW64**, instale as dependências:

```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-pkgconf mingw-w64-x86_64-opencv mingw-w64-x86_64-qt6-base
```

3. Dentro da pasta do projeto, no mesmo terminal:

```bash
g++ -std=c++17 main.cpp -o jogo.exe $(pkg-config --cflags --libs opencv5) -lwinmm
./jogo.exe
```

No PowerShell (com o MSYS2 em `C:\msys64`):

```powershell
$env:PATH = "C:\msys64\mingw64\bin;$env:PATH"
g++ -std=c++17 main.cpp -o jogo.exe (-split (pkg-config --cflags --libs opencv5)) -lwinmm
.\jogo.exe
```

A primeira linha vale para a janela aberta e é necessária para compilar e executar. Sem ela, o programa não encontra as bibliotecas.

### macOS (Homebrew)

> Estes passos ainda não foram testados em um Mac.

```bash
xcode-select --install
brew install opencv pkg-config
g++ -std=c++17 main.cpp -o jogo $(pkg-config --cflags --libs opencv5)
./jogo
```

Se a instalação for do OpenCV 4, troque `opencv5` por `opencv4`. Na primeira execução, autorize o uso da câmera para o Terminal.

O executável deve ficar na pasta principal do projeto, pois o jogo procura `recursos/` e `dados/` a partir dela.

## Como jogar

1. No menu, digite `1` e aperte Enter para jogar, `2` para ver o recorde ou `3` para sair.
2. Fique de frente para a câmera. A primeira comida aparece e o tempo começa quando o rosto é detectado.
3. Leve o nariz até o centro da comida. Cada comida vale 1 ponto.
4. A partida dura 60 segundos. O resultado fica na tela e o programa volta ao menu.
5. Para sair antes, aperte `ESC` na janela do jogo ou feche a janela.

Se o rosto sair do quadro, o tempo continua e nenhuma comida nova é criada até ele voltar. Se você estiver muito perto da câmera, pode faltar espaço para a comida: afaste-se um pouco.

## Dados e recursos

* O recorde fica em `dados/recorde.txt`, com um único número: a maior pontuação. Ele é gravado no momento em que é superado.
* O arquivo é criado pelo jogo e não vai para o Git. Para zerar o recorde, apague o arquivo.
* Se uma imagem faltar, o jogo avisa no terminal e usa as outras. Se faltarem todas, aparecem círculos coloridos.
* Autoria e licenças das mídias: [imagens](recursos/imagens/CREDITOS.txt) e [som](recursos/sons/CREDITOS.txt).

## Sobre o projeto

Projeto acadêmico para praticar programação orientada a objetos em C++, usando o OpenCV para a interação pela câmera.
