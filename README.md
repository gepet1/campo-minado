# Campo Minado Party

Campo Minado em C++ com interface gráfica feita com a biblioteca **SFML 3**. A versão inclui pixel art, efeitos sonoros e música próprios, num tema de programa de auditório. O jogo é controlado com o mouse, e o teclado serve só para pausar e voltar ao menu.

![Menu inicial](docs/menu.png)

## Funcionalidades

- Três níveis clássicos e um nível personalizado (de 2x2 até 30x30).
- Primeira jogada sempre segura.
- Revelação em cascata com animação em onda.
- Abertura das vizinhas com um clique sobre um número.
- Placar com minas restantes, cronômetro e mascote que reage às jogadas.
- Pausa com cortina de palco, durante a qual o cronômetro para.
- Pausa automática quando a janela perde o foco.
- Recordes (5 melhores tempos por nível) salvos em arquivo, com o nome digitado num teclado na tela.
- Música no menu e na partida, efeitos sonoros e botão para tirar o som.
- Animações de explosão, de tremor de tela e de confete na vitória.

## Compilação

### Requisitos

- `g++` com suporte a C++17 e `make`
- SFML **3.0** ou mais nova. O SFML 2.x não é compatível.

No Windows, o projeto roda pelo WSL. A janela abre pelo WSLg, que já vem no WSL atualizado (`wsl --update` no PowerShell). Para ter som no WSL, instale também o `libpulse0`.

### Instalando o SFML 3

Para verificar a versão do Ubuntu, use `lsb_release -a`.

**Ubuntu 26.04 ou mais novo** (o SFML 3 está no apt):

```
sudo apt install g++ make libsfml-dev
```

**Ubuntu 24.04 ou mais antigo** (o apt só oferece o SFML 2.6, então é preciso compilar o SFML 3 uma vez):

```
sudo apt install g++ make cmake git libxrandr-dev libxcursor-dev libxi-dev libudev-dev libfreetype-dev libflac-dev libvorbis-dev libgl1-mesa-dev libegl1-mesa-dev
git clone --branch 3.0.2 --depth 1 https://github.com/SFML/SFML.git
cmake -S SFML -B SFML/build -DBUILD_SHARED_LIBS=ON -DSFML_USE_SYSTEM_DEPS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build SFML/build -j4
sudo cmake --install SFML/build
sudo ldconfig
```

A pasta `SFML` pode ser apagada depois da instalação. O Makefile procura primeiro em `/usr/local/lib`, então o SFML 3 compilado é usado mesmo que um SFML 2 do apt também esteja instalado.

### Comandos do Makefile

| Comando | O que faz |
|---|---|
| `make` | Compila o jogo (gera `campo-minado`) |
| `make run` | Compila e abre o jogo |
| `make test` | Compila e roda os testes automáticos (não precisa do SFML) |
| `make experimento` | Mede a cascata num tabuleiro 1000x1000 |
| `make debug` | Compila com AddressSanitizer e UndefinedBehaviorSanitizer |
| `make clean` | Apaga os arquivos compilados |

O jogo deve ser aberto **a partir da pasta do projeto**, porque carrega os arquivos de `assets/` por caminho relativo.

Um número passado na linha de comando é usado como semente do sorteio: com `./campo-minado 42`, as minas saem sempre nas mesmas posições.

## Como jogar

O objetivo é revelar todas as células sem mina. Cada número indica quantas minas existem nas 8 células em volta.

![Partida em andamento](docs/partida.png)

### Controles

| Ação | Comando |
|---|---|
| Revelar célula | Botão esquerdo |
| Colocar ou tirar bandeira | Botão direito |
| Abrir as vizinhas de um número | Botão esquerdo sobre o número (ou botão do meio) |
| Recomeçar no mesmo nível | Clique no mascote do placar |
| Ligar ou desligar o som | Botão no canto superior direito |
| Pausar e continuar | `ESC` ou `P` |
| Voltar ao menu inicial | `M` (com o jogo pausado, terminado ou em outra tela) |

### Placar

![Placar](docs/placar.png)

O mascote muda de expressão: fica surpreso enquanto o botão está apertado sobre o tabuleiro, põe óculos escuros na vitória e fica tonto na derrota.

### Peças do tabuleiro

![Peças](docs/pecas.png)

### Regras

- A primeira jogada nunca tem mina. As minas são sorteadas só depois do primeiro clique.
- Uma célula sem minas em volta abre as vizinhas sozinha, em cascata, até chegar em células com número.
- Uma célula com bandeira não pode ser revelada até a bandeira ser retirada.
- O contador de minas mostra minas menos bandeiras, e pode ficar negativo se houver bandeiras demais.
- O cronômetro começa no primeiro clique e para durante a pausa.

### Abrir as vizinhas de um número

Quando a quantidade de bandeiras em volta de um número já revelado é igual ao próprio número, um clique sobre ele revela de uma vez todas as vizinhas sem bandeira. Se alguma bandeira estiver no lugar errado, uma mina é revelada e a partida termina.

![Abrir vizinhas](docs/abrir_vizinhas.png)

## Níveis

| Nível | Tamanho | Minas |
|---|---|---|
| Iniciante | 9 x 9 | 10 |
| Intermediário | 16 x 16 | 40 |
| Especialista | 16 x 30 | 99 |
| Personalizado | 2 a 30 linhas, 2 a 30 colunas | 1 até (células - 1) |

No nível personalizado, os valores são escolhidos arrastando as barras ou com os botões `-` e `+`. O número máximo de minas se ajusta sozinho ao tamanho do tabuleiro. Esse nível não guarda recordes.

![Nível personalizado](docs/personalizado.png)

## Pausa

A pausa fecha uma cortina sobre o tabuleiro e esconde as células. O cronômetro e a música param até a partida continuar.

![Pausa](docs/pausa.png)

## Fim da partida

**Derrota:** a mina revelada explode, a tela treme e as outras minas aparecem a partir da explosão. Bandeiras colocadas em células sem mina ganham um X.

![Explosão](docs/explosao.png)

![Derrota](docs/derrota.png)

**Vitória:** as minas restantes recebem bandeira automaticamente, as lâmpadas da moldura piscam em cores e caem confetes.

![Vitória](docs/vitoria.png)

## Recordes

Um tempo que entra entre os 5 melhores do nível abre um teclado na tela para digitar o nome (até 12 caracteres) com o mouse. Sem nome, o recorde fica como `JOGADOR`.

![Novo recorde](docs/novo_recorde.png)

Os recordes ficam no arquivo `recordes.txt`, uma linha por recorde, no formato `nivel tempo nome`. As chaves dos níveis no arquivo são `Beginner`, `Medium` e `Expert`, as mesmas da versão de terminal, então recordes antigos continuam válidos. A lista aparece no botão **Recordes** do menu.

![Recordes](docs/recordes.png)

## Estrutura do projeto

```
campo-minado/
├── assets/
│   ├── imagens/   pixel art (peças, mascotes, cenários, botões, ícones)
│   ├── sons/      efeitos sonoros (.wav) e músicas (.ogg)
│   └── fonte/     fonte Pixelify Sans e sua licença
├── docs/          imagens deste README
├── src/           código-fonte
├── testes/        testes automáticos das regras
├── experimento.cpp
├── Makefile
└── README.md
```

## Organização do código (TADs)

As regras ficam separadas da interface: `Celula`, `Tabuleiro` e `Recordes` não usam o SFML, e por isso os testes rodam sem a biblioteca.

| Classe | Arquivos | Responsabilidade |
|---|---|---|
| `Celula` | `celula.h/.cpp` | Estado de uma posição: mina, minas vizinhas, revelada e bandeira |
| `Tabuleiro` | `tabuleiro.h/.cpp` | Sorteio das minas, revelação com cascata, abertura das vizinhas, bandeiras, vitória e derrota |
| `Recordes` | `recordes.h/.cpp` | Os 5 melhores tempos por nível, lidos e salvos em arquivo |
| `Recursos` | `recursos.h/.cpp` | Carrega imagens, fonte, sons e músicas, e toca os sons |
| `Botao` | `botao.h/.cpp` | Botão clicável com os estados normal, mouse em cima e apertado |
| `TabuleiroVisual` | `tabuleiro_visual.h/.cpp` | Desenho do tabuleiro, células sob o mouse, animações e moldura com lâmpadas |
| `TecladoVirtual` | `teclado_virtual.h/.cpp` | Teclado na tela para digitar o nome do recorde |
| `Confete`, `Nuvens` | `efeitos.h/.cpp` | Partículas de confete e nuvens em movimento |
| `Jogo` | `jogo.h/.cpp` | Janela, eventos de mouse e teclado, troca de telas e desenho de cada tela |
| funções auxiliares | `desenho.h/.cpp` | Painéis redimensionáveis, texto com acentos (UTF-8), placar de LED |

Fluxo de telas controlado pela classe `Jogo`:

```
Menu ──> Partida <──> Pausa
 │         │
 │         └──> Novo recorde ──> resultado da partida
 ├──> Personalizado ──> Partida
 └──> Recordes
```

## Detalhes de implementação

- **Cascata com fila:** a revelação em cascata usa uma fila (busca em largura) em vez de recursão. Num tabuleiro de 1000x1000, a recursão estoura a pilha, enquanto a fila revela quase 1 milhão de células em poucos milissegundos (`make experimento`).
- **Animação em onda:** cada célula revelada recebe um atraso proporcional à distância até o clique, limitado a 0,6 s.
- **Pixel art nítida:** o tamanho das células na tela é sempre múltiplo de 16 pixels (16, 32, 48 ou 64), escolhido para o tabuleiro caber na janela de 1280x720.
- **Texto com acentos:** as strings do código estão em UTF-8 e são convertidas com `sf::String::fromUtf8`.

## Testes

`make test` roda 13 testes com `assert`, cobrindo a contagem de vizinhas, as posições válidas, a vitória, a derrota, a cascata (inclusive com bandeiras), as bandeiras, a primeira jogada segura, a abertura das vizinhas (com bandeira certa e errada) e a ordenação e gravação dos recordes.

## Créditos

As imagens, os efeitos sonoros e as músicas foram feitos para este projeto. A fonte é a [Pixelify Sans](https://github.com/eifetx/Pixelify-Sans), sob a SIL Open Font License (texto em `assets/fonte/OFL.txt`).
