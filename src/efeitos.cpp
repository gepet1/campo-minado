#include <cmath>
#include "desenho.h"
#include "efeitos.h"

const float GRAVIDADE = 520.f;   // pixels por segundo ao quadrado

Confete::Confete() : gerador(std::random_device{}()) {}

float Confete::sortear(float minimo, float maximo) {
  std::uniform_real_distribution<float> distribuicao(minimo, maximo);
  return distribuicao(gerador);
}

sf::Color Confete::sortear_cor() {
  const sf::Color cores[] = {COR_ROSA, COR_AMARELO, COR_CIANO, COR_VERDE, COR_LILAS, COR_LARANJA, COR_BRANCO};
  std::uniform_int_distribution<int> indice(0, 6);
  return cores[indice(gerador)];
}

void Confete::explodir(sf::Vector2f origem, int quantidade, float forca) {
  const float pi = 3.14159265f;
  for(int i=0; i<quantidade; i++) {
    // Angulo entre 200 e 340 graus: a maior parte vai para cima.
    float angulo = sortear(200.f, 340.f) * pi / 180.f;
    float rapidez = sortear(0.35f, 1.f) * forca;
    Particula p;
    p.posicao = origem;
    p.velocidade = {std::cos(angulo) * rapidez, std::sin(angulo) * rapidez};
    p.angulo = sortear(0.f, 360.f);
    p.giro = sortear(-540.f, 540.f);
    p.vida = sortear(2.5f, 4.f);
    p.forma = static_cast<int>(sortear(0.f, 7.99f));
    p.cor = sortear_cor();
    particulas.push_back(p);
  }
}

void Confete::chover(int quantidade) {
  for(int i=0; i<quantidade; i++) {
    Particula p;
    p.posicao = {sortear(0.f, LARGURA_JANELA), sortear(-120.f, -10.f)};
    p.velocidade = {sortear(-60.f, 60.f), sortear(20.f, 120.f)};
    p.angulo = sortear(0.f, 360.f);
    p.giro = sortear(-360.f, 360.f);
    p.vida = 8.f;
    p.forma = static_cast<int>(sortear(0.f, 7.99f));
    p.cor = sortear_cor();
    particulas.push_back(p);
  }
}

void Confete::atualizar(float dt) {
  for(Particula& p : particulas) {
    p.velocidade.y += GRAVIDADE * dt;
    // Resistencia do ar: o confete nao acelera sem limite e balanca para os lados.
    p.velocidade.x *= (1.f - 1.8f * dt);
    if(p.velocidade.y > 150.f)
      p.velocidade.y = 150.f;
    p.posicao += p.velocidade * dt;
    p.posicao.x += std::sin(p.angulo * 0.05f) * 30.f * dt;
    p.angulo += p.giro * dt;
    p.vida -= dt;
  }

  // Remove os confetes que acabaram ou que sairam por baixo da tela.
  std::vector<Particula> vivas;
  for(const Particula& p : particulas) {
    if(p.vida > 0.f && p.posicao.y < ALTURA_JANELA + 20.f)
      vivas.push_back(p);
  }
  particulas = vivas;
}

void Confete::desenhar(sf::RenderTarget& alvo, const sf::Texture& textura) const {
  for(const Particula& p : particulas) {
    sf::Sprite sprite(textura, sf::IntRect({p.forma * 8, 0}, {8, 8}));
    sprite.setOrigin({4.f, 4.f});
    sprite.setPosition(p.posicao);
    sprite.setRotation(sf::degrees(p.angulo));
    sprite.setScale({ESCALA, ESCALA});
    // Perto do fim da vida o confete vai ficando transparente.
    sf::Color cor = p.cor;
    if(p.vida < 1.f)
      cor.a = static_cast<std::uint8_t>(255 * p.vida);
    sprite.setColor(cor);
    alvo.draw(sprite);
  }
}

void Confete::limpar() {
  particulas.clear();
}

Nuvens::Nuvens() {
  // Posicao inicial, velocidade e tipo de cada nuvem.
  lista.push_back({{60.f, 70.f}, 9.f, 0});
  lista.push_back({{420.f, 150.f}, 14.f, 1});
  lista.push_back({{760.f, 50.f}, 7.f, 2});
  lista.push_back({{980.f, 200.f}, 11.f, 0});
  lista.push_back({{1180.f, 110.f}, 16.f, 2});
  lista.push_back({{250.f, 260.f}, 12.f, 1});
}

void Nuvens::atualizar(float dt) {
  for(Nuvem& n : lista) {
    n.posicao.x += n.velocidade * dt;
    // Quando a nuvem sai pela direita, ela volta pela esquerda.
    if(n.posicao.x > LARGURA_JANELA + 10.f)
      n.posicao.x = -220.f;
  }
}

void Nuvens::desenhar(sf::RenderTarget& alvo, const sf::Texture& textura) const {
  // Em nuvens.png ficam tres nuvens lado a lado, de tamanhos diferentes.
  const sf::IntRect recortes[3] = {
    sf::IntRect({0, 0}, {96, 32}),
    sf::IntRect({96, 0}, {64, 32}),
    sf::IntRect({160, 0}, {48, 32})
  };
  for(const Nuvem& n : lista)
    desenhar_recorte(alvo, textura, recortes[n.tipo], n.posicao, ESCALA, sf::Color(255, 255, 255, 230));
}
