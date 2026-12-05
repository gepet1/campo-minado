#include "botao.h"

Botao::Botao(sf::FloatRect area, const std::string& texto, CorBotao cor,
             unsigned int tamanho_texto, Icone icone)
  : area(area), texto(texto), cor(cor), tamanho_texto(tamanho_texto), icone(icone),
    mouse_em_cima(false), pressionado(false) {}

bool Botao::contem(sf::Vector2f ponto) const {
  return area.contains(ponto);
}

sf::FloatRect Botao::obter_area() const {
  return area;
}

void Botao::mudar_icone(Icone novo) {
  icone = novo;
}

bool Botao::atualizar(sf::Vector2f mouse) {
  bool estava = mouse_em_cima;
  mouse_em_cima = contem(mouse);
  return mouse_em_cima && !estava;
}

void Botao::pressionar(sf::Vector2f mouse) {
  if(contem(mouse))
    pressionado = true;
}

bool Botao::soltar(sf::Vector2f mouse) {
  bool clicou = pressionado && contem(mouse);
  pressionado = false;
  return clicou;
}

void Botao::desenhar(sf::RenderTarget& alvo, const Recursos& recursos) const {
  // Em botoes.png cada linha e uma cor e cada coluna um estado: normal, mouse em cima, apertado.
  int estado = 0;
  if(pressionado && mouse_em_cima)
    estado = 2;
  else if(mouse_em_cima)
    estado = 1;
  desenhar_painel(alvo, recursos.textura("botoes"), {estado * 24, cor * 24}, area);

  // O desenho do botao apertado e mais baixo, entao o conteudo desce junto.
  // O meio fica um pouco acima do centro, por causa da sombra embaixo do botao.
  float descida = (estado == 2) ? 3 * ESCALA : 0.f;
  sf::Vector2f meio(area.position.x + area.size.x / 2.f,
                    area.position.y + area.size.y / 2.f - 2 * ESCALA + descida);

  if(icone != SEM_ICONE && texto.empty()) {
    desenhar_recorte(alvo, recursos.textura("icones"), sf::IntRect({icone * 16, 0}, {16, 16}),
                     {meio.x - 16, meio.y - 16});
    return;
  }
  desenhar_texto(alvo, recursos.fonte_texto(), texto, tamanho_texto, meio, COR_BRANCO, CENTRO, 3.f);
}
