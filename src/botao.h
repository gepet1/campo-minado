#ifndef Botao_h
#define Botao_h

#include <SFML/Graphics.hpp>
#include <string>
#include "desenho.h"
#include "recursos.h"

// Botao clicavel com o mouse. Ele muda de aparencia quando o mouse passa por cima
// e quando e apertado. O clique so vale se o botao for apertado e solto em cima dele.
class Botao {
private:
  sf::FloatRect area;
  std::string texto;
  CorBotao cor;
  unsigned int tamanho_texto;
  Icone icone;
  bool mouse_em_cima;
  bool pressionado;

public:
  Botao(sf::FloatRect area, const std::string& texto, CorBotao cor,
        unsigned int tamanho_texto = 30, Icone icone = SEM_ICONE);

  bool contem(sf::Vector2f ponto) const;
  sf::FloatRect obter_area() const;
  void mudar_icone(Icone novo);

  // Atualiza a posicao do mouse. Retorna true no instante em que o mouse entra no botao.
  bool atualizar(sf::Vector2f mouse);
  void pressionar(sf::Vector2f mouse);
  // Retorna true se o botao foi clicado (apertado e solto em cima dele).
  bool soltar(sf::Vector2f mouse);

  void desenhar(sf::RenderTarget& alvo, const Recursos& recursos) const;
};

#endif
