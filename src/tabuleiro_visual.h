#ifndef TabuleiroVisual_h
#define TabuleiroVisual_h

#include <SFML/Graphics.hpp>
#include <vector>
#include "recursos.h"
#include "tabuleiro.h"

// O que o desenho do tabuleiro precisa saber sobre o mouse.
struct EstadoMouse {
  int linha;         // celula embaixo do mouse (-1 quando o mouse esta fora do tabuleiro)
  int coluna;
  bool apertando;    // botao esquerdo apertado em cima do tabuleiro
};

// Cuida da aparencia do tabuleiro: posicao na tela, tamanho das celulas, animacoes
// e a moldura com lampadas. As regras do jogo continuam na classe Tabuleiro.
class TabuleiroVisual {
private:
  int linhas;
  int colunas;
  float lado;                // tamanho de cada celula na tela, em pixels
  sf::Vector2f origem;       // canto superior esquerdo da primeira celula
  std::vector<std::vector<float>> inicio_revelacao;   // quando cada celula aparece (-1: ainda nao)
  std::vector<std::vector<float>> inicio_bandeira;    // quando cada bandeira foi colocada
  int linha_explosao;
  int coluna_explosao;
  float instante_fim;        // -1 enquanto a partida nao acabou
  bool venceu;

  float atraso_fim(int linha, int coluna) const;
  void desenhar_moldura(sf::RenderTarget& alvo, const Recursos& rec, float agora) const;
  void desenhar_celula(sf::RenderTarget& alvo, const Tabuleiro& tab, const Recursos& rec,
                       int i, int j, float agora, bool apertada, bool mouse_em_cima) const;

public:
  TabuleiroVisual();

  // Escolhe o tamanho das celulas para o tabuleiro caber na area indicada e o centraliza nela.
  void preparar(int linhas, int colunas, sf::FloatRect area);

  // Converte um ponto da tela em linha e coluna. Retorna false se o ponto estiver fora do tabuleiro.
  bool celula_no_ponto(sf::Vector2f ponto, int& linha, int& coluna) const;

  // Programa a animacao das celulas que acabaram de ser reveladas. As que ficam
  // mais longe da jogada aparecem um pouco depois, formando uma onda.
  void animar_revelacao(const Tabuleiro& tab, int linha, int coluna, float agora);
  void animar_bandeira(int linha, int coluna, float agora);

  // Avisa que a partida acabou. Na derrota, linha e coluna indicam a mina que explodiu.
  void marcar_fim(bool vitoria, int linha, int coluna, float agora);

  sf::FloatRect area_celulas() const;
  sf::Vector2f centro_celula(int linha, int coluna) const;

  void desenhar(sf::RenderTarget& alvo, const Tabuleiro& tab, const Recursos& rec,
                float agora, EstadoMouse mouse) const;
};

#endif
