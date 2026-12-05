# Campo Minado Party

Minha versão do clássico Campo Minado, feita em C++. Ela começou no terminal e agora tem interface gráfica feita com a biblioteca SFML, com imagens em pixel art, efeitos sonoros e música, num clima de programa de auditório: bloquinhos de gelatina, bandeirinhas de festa e lâmpadas piscando em volta do tabuleiro. O objetivo continua o mesmo: descobrir todas as células sem mina sem explodir nenhuma. Fiz este projeto para praticar o que estou aprendendo na faculdade de Ciência da Computação. Espero que goste!

![Menu do jogo](docs/menu.png)

![Partida em andamento](docs/partida.png)

## Como jogar

Você precisa do `g++`, do `make` e da biblioteca **SFML 3** instalados. Eu uso no WSL: a janela do jogo abre pelo WSLg, que já vem no WSL atualizado (se ela não abrir, rode `wsl --update` no PowerShell). Se o jogo abrir sem som no WSL, instale o `libpulse0` com `sudo apt install libpulse0`.

### Instalando o SFML 3

Primeiro veja a versão do seu Ubuntu com `lsb_release -a`.

**Ubuntu 26.04 ou mais novo:** o SFML 3 já vem pelo apt.

```
sudo apt install g++ make libsfml-dev
```

**Ubuntu 24.04 (ou mais antigo):** o apt só tem o SFML 2, que não serve para este projeto. Dá para compilar o SFML 3 uma vez só, com estes comandos:

```
sudo apt install g++ make cmake git libxrandr-dev libxcursor-dev libxi-dev libudev-dev libfreetype-dev libflac-dev libvorbis-dev libgl1-mesa-dev libegl1-mesa-dev
git clone --branch 3.0.2 --depth 1 https://github.com/SFML/SFML.git
cmake -S SFML -B SFML/build -DBUILD_SHARED_LIBS=ON -DSFML_USE_SYSTEM_DEPS=ON -DCMAKE_BUILD_TYPE=Release
cmake --build SFML/build -j4
sudo cmake --install SFML/build
sudo ldconfig
```

A compilação do SFML demora alguns minutos. Depois disso a pasta `SFML` pode ser apagada.

### Rodando o jogo

Dentro da pasta do projeto, digite:

```
make run
```

O jogo precisa ser aberto de dentro da pasta do projeto, porque as imagens e os sons ficam na pasta `assets`.

Também dá para rodar os testes com `make test` (eles não precisam do SFML) e apagar os arquivos compilados com `make clean`.

Se um número for passado ao abrir o jogo (ex.: `./campo-minado 42`), ele é usado como semente, e as minas saem sempre nas mesmas posições.

## Controles

O jogo é todo feito com o mouse. O teclado só serve para pausar e para voltar ao menu inicial.

- **Botão esquerdo** numa célula escondida: revela a célula.
- **Botão direito**: coloca uma bandeira (ou tira, se já tiver uma).
- **Botão esquerdo num número já revelado** (ou botão do meio): se a quantidade de bandeiras em volta for igual ao número, revela de uma vez todas as vizinhas sem bandeira.
- **Rosto do mascote**, no alto da tela: começa outra partida no mesmo nível.
- **Botão de som**, no canto de cima: liga e desliga a música e os efeitos.
- **ESC** ou **P**: pausa e continua a partida (o tempo para durante a pausa).
- **M**: volta ao menu inicial (com o jogo pausado, terminado ou em outra tela).

O jogo também pausa sozinho se você trocar de janela no meio de uma partida.

## Regras

- Se revelar uma célula com mina, você perde.
- A primeira jogada nunca tem mina.
- Cada célula sem mina mostra quantas minas existem nas 8 células em volta dela.
- Você pode marcar com uma bandeira as células onde acha que tem mina. A bandeira é só um lembrete, e uma célula marcada não pode ser revelada até você tirar a bandeira.
- Quando uma célula não tem nenhuma mina em volta, as vizinhas dela são reveladas sozinhas, e isso continua até chegar nas células com números.
- O contador rosa, no alto da tela, mostra quantas minas faltam marcar (minas menos bandeiras).
- O cronômetro começa no primeiro clique.
- Você vence quando revelar todas as células sem mina.

## Níveis

- Iniciante -> 9x9, 10 minas.
- Intermediário -> 16x16, 40 minas.
- Especialista -> 16x30, 99 minas.
- Personalizado -> você escolhe com as barras quantas linhas (2 a 30), quantas colunas (2 a 30) e quantas minas quer.

## Recordes

O jogo marca quanto tempo você levou para vencer. Se for um dos 5 melhores tempos do nível, aparece um teclado na tela para você escrever seu nome com o mouse, e o tempo é guardado no arquivo `recordes.txt`. Dá para ver os recordes pelo botão "Recordes" do menu. O arquivo continua no mesmo formato da versão de terminal, então os recordes antigos continuam valendo.

## Como o projeto está organizado

```
campo-minado/
├── assets/
│   ├── imagens/  pixel art do jogo (peças, mascotes, cenários, botões...)
│   ├── sons/     efeitos sonoros e músicas
│   └── fonte/    fonte Pixelify Sans e a licença dela
├── docs/         imagens usadas neste README
├── src/          código do jogo
├── testes/       testes automáticos das regras
├── experimento.cpp
├── Makefile
└── README.md
```

## Curiosidade: a revelação em cascata

Quando você revela uma célula sem minas em volta, o jogo precisa abrir as vizinhas dela, depois as vizinhas das vizinhas, e assim por diante. Dá para fazer isso com recursão (uma função que chama ela mesma), mas num tabuleiro gigante, de 1000x1000, a função chama ela mesma tantas vezes que o programa fecha com erro. Por isso usei uma fila: o jogo vai guardando as células que ainda precisa abrir e trata uma de cada vez. O arquivo `experimento.cpp` testa exatamente esse caso (rode com `make experimento`).

Na versão gráfica, as células abertas pela cascata aparecem em forma de onda: quanto mais longe do clique, mais tarde a célula aparece.

## O que aprendi

- Separar o programa em partes (célula, tabuleiro e recordes), cada uma com sua função.
- Usar `vector` para montar tabuleiros de tamanhos diferentes.
- Sortear as minas com números aleatórios.
- Tratar o que o usuário digita sem o programa quebrar.
- Que recursão nem sempre é a melhor escolha.
- Salvar e ler dados de um arquivo.
- Testar o código com `assert`.
- Usar Makefile, Git e GitHub.

## TADs (para o programador)

As regras do jogo ficam em Célula, Tabuleiro e Recordes, que não dependem do SFML. O resto cuida da parte gráfica.

### Célula

Guarda o estado de uma posição do tabuleiro: se tem mina, quantas minas tem em volta, se já foi revelada e se tem bandeira. Dá para consultar e mudar essas informações, revelar a célula e colocar ou tirar a bandeira.

### Tabuleiro

Guarda as células numa matriz feita com `vector`. Ele sorteia as minas depois da primeira jogada, calcula quantas minas cada célula tem em volta, revela as células (com a cascata), revela as vizinhas de um número quando as bandeiras em volta estão completas, coloca e tira bandeiras e diz se o jogador ganhou ou perdeu.

### Recordes

Guarda os 5 melhores tempos de cada nível, em ordem, e salva tudo no arquivo `recordes.txt`.

### Recursos

Carrega uma vez só as imagens, a fonte, os efeitos sonoros e as músicas, e toca os sons quando o jogo pede.

### Botao

Botão clicável com o mouse, que muda de aparência quando o mouse passa por cima e quando é apertado.

### TabuleiroVisual

Cuida da aparência do tabuleiro: o tamanho das células na tela, qual célula está embaixo do mouse, as animações (onda da cascata, bandeira caindo, explosão) e a moldura com lâmpadas.

### TecladoVirtual

Teclado desenhado na tela para escrever o nome do recorde só com o mouse.

### Confete e Nuvens

Efeitos de enfeite: confete caindo nas comemorações e nuvens passando no céu.

### Jogo

Junta tudo: abre a janela, trata o mouse e o teclado, troca entre as telas (menu, nível personalizado, recordes, partida, pausa e novo recorde) e desenha cada uma delas.

## Créditos

As imagens, os efeitos sonoros e as músicas foram feitos especialmente para este projeto. A fonte é a [Pixelify Sans](https://github.com/eifetx/Pixelify-Sans), distribuída sob a licença SIL Open Font License (o texto da licença está em `assets/fonte/OFL.txt`).
