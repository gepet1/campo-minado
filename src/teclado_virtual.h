#ifndef TecladoVirtual_h
#define TecladoVirtual_h

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "botao.h"
#include "recursos.h"

// Teclado desenhado na tela para o jogador escrever o nome do recorde usando so o mouse.
class TecladoVirtual {
private:
  std::vector<Botao> teclas;
  std::vector<std::string> valores;   // o que cada tecla faz: uma letra, " ", "APAGAR" ou "OK"
  std::string nome;
  sf::FloatRect campo;                // retangulo onde o nome aparece

public:
  static const std::size_t TAMANHO_MAXIMO = 12;

  TecladoVirtual();

  // Monta as teclas a partir do ponto indicado (meio da linha de cima do teclado).
  void montar(sf::Vector2f topo);
  void limpar();
  std::string obter_nome() const;

  // Retorna true no instante em que o mouse entra em alguma tecla.
  bool atualizar(sf::Vector2f mouse);
  void pressionar(sf::Vector2f mouse);
  // Retorna 1 se uma letra foi escrita ou apagada, 2 se o jogador clicou em OK e 0 se nada aconteceu.
  int soltar(sf::Vector2f mouse);

  void desenhar(sf::RenderTarget& alvo, const Recursos& recursos, float agora) const;
};

#endif
