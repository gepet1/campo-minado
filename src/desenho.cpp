#include <cmath>
#include <iomanip>
#include <sstream>
#include "desenho.h"

sf::String texto_utf8(const std::string& texto) {
  return sf::String::fromUtf8(texto.begin(), texto.end());
}

void desenhar_recorte(sf::RenderTarget& alvo, const sf::Texture& textura, sf::IntRect recorte,
                      sf::Vector2f posicao, float escala, sf::Color cor) {
  sf::Sprite sprite(textura, recorte);
  sprite.setPosition({std::round(posicao.x), std::round(posicao.y)});
  sprite.setScale({escala, escala});
  sprite.setColor(cor);
  alvo.draw(sprite);
}

void desenhar_no_centro(sf::RenderTarget& alvo, const sf::Texture& textura, sf::IntRect recorte,
                        sf::Vector2f centro, float escala, sf::Color cor) {
  sf::Sprite sprite(textura, recorte);
  sprite.setOrigin({recorte.size.x / 2.f, recorte.size.y / 2.f});
  sprite.setPosition({std::round(centro.x), std::round(centro.y)});
  sprite.setScale({escala, escala});
  sprite.setColor(cor);
  alvo.draw(sprite);
}

void desenhar_texto(sf::RenderTarget& alvo, const sf::Font& fonte, const std::string& texto,
                    unsigned int tamanho, sf::Vector2f posicao, sf::Color cor,
                    Alinhamento alinhamento, float contorno, sf::Color cor_contorno) {
  sf::Text t(fonte, texto_utf8(texto), tamanho);
  t.setFillColor(cor);
  if(contorno > 0.f) {
    t.setOutlineThickness(contorno);
    t.setOutlineColor(cor_contorno);
  }

  sf::FloatRect limites = t.getLocalBounds();
  float origem_x = limites.position.x;
  if(alinhamento == CENTRO)
    origem_x = limites.position.x + limites.size.x / 2.f;
  else if(alinhamento == DIREITA)
    origem_x = limites.position.x + limites.size.x;
  // Na vertical usamos uma proporcao fixa do tamanho da letra, assim textos
  // diferentes (com ou sem acento, por exemplo) ficam na mesma altura.
  float origem_y = tamanho * 0.66f;

  t.setOrigin({std::round(origem_x), std::round(origem_y)});
  t.setPosition({std::round(posicao.x), std::round(posicao.y)});
  alvo.draw(t);
}

void desenhar_painel(sf::RenderTarget& alvo, const sf::Texture& textura, sf::Vector2i origem,
                     sf::FloatRect destino, float escala) {
  const int canto = 8;                 // tamanho do canto no desenho original
  const float canto_tela = canto * escala;

  float x[3] = {destino.position.x, destino.position.x + canto_tela,
                destino.position.x + destino.size.x - canto_tela};
  float y[3] = {destino.position.y, destino.position.y + canto_tela,
                destino.position.y + destino.size.y - canto_tela};
  float largura[3] = {canto_tela, destino.size.x - 2 * canto_tela, canto_tela};
  float altura[3] = {canto_tela, destino.size.y - 2 * canto_tela, canto_tela};

  for(int i=0; i<3; i++) {
    for(int j=0; j<3; j++) {
      if(largura[i] <= 0 || altura[j] <= 0)
        continue;
      sf::Sprite parte(textura, sf::IntRect({origem.x + i * canto, origem.y + j * canto}, {canto, canto}));
      parte.setPosition({std::round(x[i]), std::round(y[j])});
      parte.setScale({std::round(largura[i]) / canto, std::round(altura[j]) / canto});
      alvo.draw(parte);
    }
  }
}

void desenhar_placar(sf::RenderTarget& alvo, const sf::Texture& digitos, int valor, int casas,
                     sf::Vector2f posicao, sf::Color cor, float escala) {
  // O maior numero que cabe nas casas (999 para 3 casas, por exemplo).
  int maximo = 1;
  for(int i=0; i<casas; i++)
    maximo *= 10;
  maximo--;

  std::string texto;
  if(valor < 0) {
    int limite = maximo / 10;
    int positivo = (-valor > limite) ? limite : -valor;
    std::ostringstream saida;
    saida << '-' << std::setw(casas - 1) << std::setfill('0') << positivo;
    texto = saida.str();
  }
  else {
    std::ostringstream saida;
    saida << std::setw(casas) << std::setfill('0') << (valor > maximo ? maximo : valor);
    texto = saida.str();
  }

  // Em digitos.png ficam, nesta ordem: 0 1 2 3 4 5 6 7 8 9 - (espaco)
  const int largura = 10, altura = 16, espaco = 2;
  for(std::size_t i=0; i<texto.size(); i++) {
    int indice = (texto[i] == '-') ? 10 : texto[i] - '0';
    sf::Vector2f ponto(posicao.x + i * (largura + espaco) * escala, posicao.y);
    desenhar_recorte(alvo, digitos, sf::IntRect({indice * largura, 0}, {largura, altura}), ponto, escala, cor);
  }
}

std::string formatar_tempo(double segundos) {
  std::ostringstream saida;
  saida << std::fixed << std::setprecision(1) << segundos;
  std::string texto = saida.str();
  for(char& c : texto) {
    if(c == '.')
      c = ',';
  }
  return texto + " s";
}
