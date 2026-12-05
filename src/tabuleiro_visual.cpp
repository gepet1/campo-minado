#include <cmath>
#include "desenho.h"
#include "tabuleiro_visual.h"

// Largura da moldura em volta das celulas.
const float MARGEM = 28.f;

// As imagens das pecas tem 16x16 pixels.
const int PECA = 16;

// Posicao de cada desenho em pecas.png (coluna, linha).
const sf::Vector2i BLOCO(0, 0);           // colunas 0 e 1: bloco rosa e lilas
const sf::Vector2i BLOCO_CLARO(2, 0);     // colunas 2 e 3: mouse em cima
const sf::Vector2i BLOCO_APERTADO(4, 0);  // colunas 4 e 5: apertado
const sf::Vector2i PISO(6, 0);            // colunas 6 e 7: celula revelada
const sf::Vector2i PISO_EXPLODIDO(8, 0);
const sf::Vector2i NUMEROS(0, 1);         // numeros de 1 a 8, um em cada coluna
const sf::Vector2i BANDEIRA(0, 2);
const sf::Vector2i MINA(1, 2);
const sf::Vector2i MINA_ESTOURADA(2, 2);
const sf::Vector2i XIS(3, 2);

// Retorna o recorte de pecas.png na coluna e linha indicadas.
sf::IntRect peca(sf::Vector2i posicao, int deslocamento = 0) {
  return sf::IntRect({(posicao.x + deslocamento) * PECA, posicao.y * PECA}, {PECA, PECA});
}

TabuleiroVisual::TabuleiroVisual()
  : linhas(0), colunas(0), lado(32.f), origem(0.f, 0.f),
    linha_explosao(-1), coluna_explosao(-1), instante_fim(-1.f), venceu(false) {}

void TabuleiroVisual::preparar(int linhas, int colunas, sf::FloatRect area) {
  this->linhas = linhas;
  this->colunas = colunas;

  // Maior tamanho que cabe na area, arredondado para baixo para um multiplo de 16.
  // Assim cada pixel do desenho vira um quadrado inteiro e a arte fica nitida.
  float cabe_largura = (area.size.x - 2 * MARGEM) / colunas;
  float cabe_altura = (area.size.y - 2 * MARGEM) / linhas;
  float maior = std::min(cabe_largura, cabe_altura);
  lado = std::floor(maior / PECA) * PECA;
  if(lado < PECA)
    lado = PECA;
  if(lado > 4 * PECA)
    lado = 4 * PECA;

  float largura = colunas * lado;
  float altura = linhas * lado;
  origem.x = std::round(area.position.x + (area.size.x - largura) / 2.f);
  origem.y = std::round(area.position.y + (area.size.y - altura) / 2.f);

  inicio_revelacao.assign(linhas, std::vector<float>(colunas, -1.f));
  inicio_bandeira.assign(linhas, std::vector<float>(colunas, -10.f));
  linha_explosao = -1;
  coluna_explosao = -1;
  instante_fim = -1.f;
  venceu = false;
}

bool TabuleiroVisual::celula_no_ponto(sf::Vector2f ponto, int& linha, int& coluna) const {
  if(!area_celulas().contains(ponto))
    return false;
  linha = static_cast<int>((ponto.y - origem.y) / lado);
  coluna = static_cast<int>((ponto.x - origem.x) / lado);
  return linha >= 0 && linha < linhas && coluna >= 0 && coluna < colunas;
}

void TabuleiroVisual::animar_revelacao(const Tabuleiro& tab, int linha, int coluna, float agora) {
  for(int i=0; i<linhas; i++) {
    for(int j=0; j<colunas; j++) {
      if(tab.celula(i,j).esta_revelada() && inicio_revelacao[i][j] < 0.f) {
        float distancia = std::sqrt(static_cast<float>((i-linha)*(i-linha) + (j-coluna)*(j-coluna)));
        float atraso = distancia * 0.025f;
        if(atraso > 0.6f)
          atraso = 0.6f;
        inicio_revelacao[i][j] = agora + atraso;
      }
    }
  }
}

void TabuleiroVisual::animar_bandeira(int linha, int coluna, float agora) {
  inicio_bandeira[linha][coluna] = agora;
}

void TabuleiroVisual::marcar_fim(bool vitoria, int linha, int coluna, float agora) {
  venceu = vitoria;
  linha_explosao = linha;
  coluna_explosao = coluna;
  instante_fim = agora;
}

sf::FloatRect TabuleiroVisual::area_celulas() const {
  return sf::FloatRect(origem, {colunas * lado, linhas * lado});
}

sf::Vector2f TabuleiroVisual::centro_celula(int linha, int coluna) const {
  return {origem.x + coluna * lado + lado / 2.f, origem.y + linha * lado + lado / 2.f};
}

// Tempo, depois do fim da partida, para a mina (ou bandeira) desta celula aparecer.
float TabuleiroVisual::atraso_fim(int linha, int coluna) const {
  if(venceu) {
    float atraso = 0.1f + (linha + coluna) * 0.02f;
    return atraso > 1.f ? 1.f : atraso;
  }
  float dl = static_cast<float>(linha - linha_explosao);
  float dc = static_cast<float>(coluna - coluna_explosao);
  float atraso = 0.35f + std::sqrt(dl*dl + dc*dc) * 0.045f;
  return atraso > 1.3f ? 1.3f : atraso;
}

void TabuleiroVisual::desenhar_moldura(sf::RenderTarget& alvo, const Recursos& rec, float agora) const {
  sf::FloatRect celulas = area_celulas();
  sf::Vector2f canto(celulas.position.x - MARGEM, celulas.position.y - MARGEM);
  sf::Vector2f tamanho(celulas.size.x + 2 * MARGEM, celulas.size.y + 2 * MARGEM);

  sf::RectangleShape sombra(tamanho);
  sombra.setPosition(canto + sf::Vector2f(8.f, 10.f));
  sombra.setFillColor(sf::Color(43, 29, 79, 90));
  alvo.draw(sombra);

  sf::RectangleShape moldura(tamanho);
  moldura.setPosition(canto);
  moldura.setFillColor(COR_ROXO);
  moldura.setOutlineThickness(4.f);
  moldura.setOutlineColor(COR_CONTORNO);
  alvo.draw(moldura);

  // Faixa clara em cima e escura embaixo, para a moldura parecer ter volume.
  sf::RectangleShape luz({tamanho.x, 4.f});
  luz.setPosition(canto);
  luz.setFillColor(sf::Color(115, 82, 214));
  alvo.draw(luz);
  sf::RectangleShape escuro({tamanho.x, 6.f});
  escuro.setPosition({canto.x, canto.y + tamanho.y - 6.f});
  escuro.setFillColor(sf::Color(52, 34, 110));
  alvo.draw(escuro);

  // Fundo escuro logo atras das celulas (aparece nos cantos arredondados dos blocos).
  sf::RectangleShape bandeja(celulas.size + sf::Vector2f(12.f, 12.f));
  bandeja.setPosition(celulas.position - sf::Vector2f(6.f, 6.f));
  bandeja.setFillColor(COR_CONTORNO);
  alvo.draw(bandeja);

  // Lampadas no meio da moldura, como num palco de programa de auditorio.
  const sf::Texture& lampadas = rec.textura("lampadas");
  const sf::Color cores[5] = {COR_AMARELO, COR_ROSA, COR_CIANO, COR_VERDE, COR_LARANJA};
  float esquerda = canto.x + MARGEM / 2.f, direita = canto.x + tamanho.x - MARGEM / 2.f;
  float topo = canto.y + MARGEM / 2.f, base = canto.y + tamanho.y - MARGEM / 2.f;

  std::vector<sf::Vector2f> pontos;
  int na_largura = static_cast<int>((direita - esquerda) / 30.f);
  int na_altura = static_cast<int>((base - topo) / 30.f);
  if(na_largura < 1) na_largura = 1;
  if(na_altura < 1) na_altura = 1;
  for(int k=0; k<na_largura; k++)
    pontos.push_back({esquerda + (direita - esquerda) * k / na_largura, topo});
  for(int k=0; k<na_altura; k++)
    pontos.push_back({direita, topo + (base - topo) * k / na_altura});
  for(int k=0; k<na_largura; k++)
    pontos.push_back({direita - (direita - esquerda) * k / na_largura, base});
  for(int k=0; k<na_altura; k++)
    pontos.push_back({esquerda, base - (base - topo) * k / na_altura});

  int passo = static_cast<int>(agora * 7.f);
  for(std::size_t k=0; k<pontos.size(); k++) {
    bool acesa;
    sf::Color cor;
    if(instante_fim >= 0.f && venceu) {
      acesa = true;
      cor = cores[(k + static_cast<std::size_t>(agora * 12.f)) % 5];
    }
    else if(instante_fim >= 0.f) {
      acesa = static_cast<int>((agora - instante_fim) * 5.f) % 2 == 0;
      cor = COR_VERMELHO;
    }
    else {
      acesa = (static_cast<int>(k) + passo) % 3 == 0;
      cor = cores[k % 3];
    }

    if(acesa) {
      sf::Sprite brilho(lampadas, sf::IntRect({16, 0}, {16, 16}));
      brilho.setOrigin({8.f, 8.f});
      brilho.setPosition(pontos[k]);
      brilho.setScale({ESCALA, ESCALA});
      brilho.setColor(cor);
      alvo.draw(brilho, sf::BlendAdd);
      desenhar_no_centro(alvo, lampadas, sf::IntRect({8, 0}, {8, 8}), pontos[k], ESCALA, cor);
    }
    else {
      desenhar_no_centro(alvo, lampadas, sf::IntRect({0, 0}, {8, 8}), pontos[k], ESCALA);
    }
  }
}

void TabuleiroVisual::desenhar_celula(sf::RenderTarget& alvo, const Tabuleiro& tab, const Recursos& rec,
                                      int i, int j, float agora, bool apertada, bool mouse_em_cima) const {
  const Celula& celula = tab.celula(i,j);
  const sf::Texture& pecas = rec.textura("pecas");
  float escala = lado / PECA;
  sf::Vector2f canto(origem.x + j * lado, origem.y + i * lado);
  sf::Vector2f centro = centro_celula(i, j);
  int cor = (i + j) % 2;   // as celulas alternam entre rosa e lilas, como um tabuleiro de xadrez
  bool fim = instante_fim >= 0.f;

  // Celula revelada (depois que a onda de animacao chegou nela).
  if(celula.esta_revelada() && inicio_revelacao[i][j] >= 0.f && agora >= inicio_revelacao[i][j]) {
    float t = agora - inicio_revelacao[i][j];
    if(celula.tem_mina()) {
      desenhar_recorte(alvo, pecas, peca(PISO_EXPLODIDO), canto, escala);
      desenhar_recorte(alvo, pecas, peca(MINA_ESTOURADA), canto, escala);
    }
    else {
      desenhar_recorte(alvo, pecas, peca(PISO, cor), canto, escala);
      int numero = celula.verificar_vizinhas();
      if(numero > 0) {
        // O numero aparece dando um pulinho.
        float pulo = 1.f;
        if(t < 0.2f)
          pulo = 1.f + 0.35f * std::sin(t / 0.2f * 3.14159f);
        desenhar_no_centro(alvo, pecas, peca(NUMEROS, numero - 1), centro, escala * pulo);
      }
    }
    // No comeco, o bloco que cobria a celula encolhe ate sumir.
    if(t < 0.15f)
      desenhar_no_centro(alvo, pecas, peca(BLOCO, cor), centro, escala * (1.f - t / 0.15f));
    return;
  }

  // Na derrota, as minas escondidas aparecem uma por uma a partir da explosao.
  if(fim && !venceu && celula.tem_mina() && !celula.verificar_flag()) {
    float t = agora - instante_fim - atraso_fim(i, j);
    if(t >= 0.f) {
      float pulo = (t < 0.15f) ? 1.f + 0.4f * std::sin(t / 0.15f * 3.14159f) : 1.f;
      desenhar_recorte(alvo, pecas, peca(PISO, cor), canto, escala);
      desenhar_no_centro(alvo, pecas, peca(MINA), centro, escala * pulo);
      return;
    }
  }

  // Celula escondida.
  sf::Vector2i bloco = BLOCO;
  if(apertada)
    bloco = BLOCO_APERTADO;
  else if(mouse_em_cima)
    bloco = BLOCO_CLARO;
  desenhar_recorte(alvo, pecas, peca(bloco, cor), canto, escala);

  if(celula.verificar_flag()) {
    // A bandeira cai do alto quando e colocada.
    float t = agora - inicio_bandeira[i][j];
    float queda = 0.f;
    if(t < 0.18f)
      queda = -(1.f - t / 0.18f) * (1.f - t / 0.18f) * lado * 0.6f;
    desenhar_recorte(alvo, pecas, peca(BANDEIRA), {canto.x, canto.y + queda}, escala);
    // Na derrota, uma bandeira sem mina embaixo ganha um X.
    if(fim && !venceu && !celula.tem_mina() && agora - instante_fim > atraso_fim(i, j))
      desenhar_recorte(alvo, pecas, peca(XIS), canto, escala);
  }
  else if(fim && venceu && celula.tem_mina()) {
    // Na vitoria, as minas que ficaram sem bandeira ganham uma automaticamente.
    float t = agora - instante_fim - atraso_fim(i, j);
    if(t >= 0.f) {
      float pulo = (t < 0.15f) ? 1.f + 0.4f * std::sin(t / 0.15f * 3.14159f) : 1.f;
      desenhar_no_centro(alvo, pecas, peca(BANDEIRA), centro, escala * pulo);
    }
  }
}

void TabuleiroVisual::desenhar(sf::RenderTarget& alvo, const Tabuleiro& tab, const Recursos& rec,
                               float agora, EstadoMouse mouse) const {
  desenhar_moldura(alvo, rec, agora);

  bool fim = instante_fim >= 0.f;
  bool mouse_dentro = mouse.linha >= 0 && mouse.coluna >= 0;
  bool mouse_em_revelada = mouse_dentro && tab.celula(mouse.linha, mouse.coluna).esta_revelada();

  for(int i=0; i<linhas; i++) {
    for(int j=0; j<colunas; j++) {
      bool em_cima = !fim && mouse_dentro && i == mouse.linha && j == mouse.coluna;
      bool apertada = false;
      if(!fim && mouse.apertando && mouse_dentro && !tab.celula(i,j).esta_revelada()
         && !tab.celula(i,j).verificar_flag()) {
        if(mouse_em_revelada) {
          // Apertando um numero: as vizinhas escondidas afundam, mostrando o que sera revelado.
          apertada = std::abs(i - mouse.linha) <= 1 && std::abs(j - mouse.coluna) <= 1;
        }
        else {
          apertada = em_cima;
        }
      }
      desenhar_celula(alvo, tab, rec, i, j, agora, apertada, em_cima);
    }
  }

  // Explosao animada por cima da mina que o jogador revelou.
  if(fim && !venceu && linha_explosao >= 0) {
    int quadro = static_cast<int>((agora - instante_fim) / 0.08f);
    if(quadro < 6) {
      desenhar_no_centro(alvo, rec.textura("explosao"), sf::IntRect({quadro * 32, 0}, {32, 32}),
                         centro_celula(linha_explosao, coluna_explosao), lado / PECA * 2.f);
    }
  }
}
