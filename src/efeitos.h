#ifndef Efeitos_h
#define Efeitos_h

#include <SFML/Graphics.hpp>
#include <random>
#include <vector>

// Um pedacinho de confete.
struct Particula {
  sf::Vector2f posicao;
  sf::Vector2f velocidade;   // pixels por segundo
  float angulo;              // em graus
  float giro;                // graus por segundo
  float vida;                // segundos que faltam para sumir
  int forma;                 // desenho usado em confete.png (0 a 7)
  sf::Color cor;
};

// Confete que cai com gravidade e gira, usado nas comemoracoes.
class Confete {
private:
  std::vector<Particula> particulas;
  std::mt19937 gerador;

  float sortear(float minimo, float maximo);
  sf::Color sortear_cor();

public:
  Confete();

  // Solta confetes a partir de um ponto, espalhando para cima e para os lados.
  void explodir(sf::Vector2f origem, int quantidade, float forca);
  // Solta confetes caindo do alto da tela.
  void chover(int quantidade);
  void atualizar(float dt);
  void desenhar(sf::RenderTarget& alvo, const sf::Texture& textura) const;
  void limpar();
};

// Nuvens que passam devagar pelo ceu.
class Nuvens {
private:
  struct Nuvem {
    sf::Vector2f posicao;
    float velocidade;
    int tipo;                // 0 grande, 1 media, 2 pequena
  };
  std::vector<Nuvem> lista;

public:
  Nuvens();
  void atualizar(float dt);
  void desenhar(sf::RenderTarget& alvo, const sf::Texture& textura) const;
};

#endif
