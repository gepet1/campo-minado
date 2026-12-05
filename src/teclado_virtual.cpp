#include <cmath>
#include "desenho.h"
#include "teclado_virtual.h"

const float TECLA = 52.f;     // lado de cada tecla de letra
const float ESPACO = 8.f;     // distancia entre as teclas

TecladoVirtual::TecladoVirtual() {}

void TecladoVirtual::montar(sf::Vector2f topo) {
  teclas.clear();
  valores.clear();

  campo = sf::FloatRect({topo.x - 220.f, topo.y}, {440.f, 60.f});

  const std::string linhas[3] = {"ABCDEFGHIJ", "KLMNOPQRST", "UVWXYZ"};
  float y = topo.y + 84.f;
  for(int l=0; l<3; l++) {
    // A ultima linha tambem tem a tecla de espaco, com a largura de 3 teclas.
    float largura_linha = linhas[l].size() * (TECLA + ESPACO) - ESPACO;
    if(l == 2)
      largura_linha += ESPACO + 3 * TECLA + 2 * ESPACO;
    float x = topo.x - largura_linha / 2.f;
    for(char letra : linhas[l]) {
      teclas.push_back(Botao({{x, y}, {TECLA, TECLA}}, std::string(1, letra), LILAS, 30));
      valores.push_back(std::string(1, letra));
      x += TECLA + ESPACO;
    }
    if(l == 2) {
      teclas.push_back(Botao({{x, y}, {3 * TECLA + 2 * ESPACO, TECLA}}, "ESPAÇO", CIANO, 20));
      valores.push_back(" ");
    }
    y += TECLA + ESPACO;
  }

  teclas.push_back(Botao({{topo.x - 230.f, y + 6.f}, {220.f, 56.f}}, "APAGAR", ROSA, 30));
  valores.push_back("APAGAR");
  teclas.push_back(Botao({{topo.x + 10.f, y + 6.f}, {220.f, 56.f}}, "OK", VERDE, 30));
  valores.push_back("OK");
}

void TecladoVirtual::limpar() {
  nome.clear();
}

std::string TecladoVirtual::obter_nome() const {
  // Tira os espacos do comeco e do fim. Sem nome, o recorde fica como JOGADOR.
  std::size_t inicio = nome.find_first_not_of(' ');
  if(inicio == std::string::npos)
    return "JOGADOR";
  std::size_t fim = nome.find_last_not_of(' ');
  return nome.substr(inicio, fim - inicio + 1);
}

bool TecladoVirtual::atualizar(sf::Vector2f mouse) {
  bool entrou = false;
  for(Botao& tecla : teclas) {
    if(tecla.atualizar(mouse))
      entrou = true;
  }
  return entrou;
}

void TecladoVirtual::pressionar(sf::Vector2f mouse) {
  for(Botao& tecla : teclas)
    tecla.pressionar(mouse);
}

int TecladoVirtual::soltar(sf::Vector2f mouse) {
  int resultado = 0;
  for(std::size_t i=0; i<teclas.size(); i++) {
    if(!teclas[i].soltar(mouse))
      continue;
    if(valores[i] == "OK") {
      resultado = 2;
    }
    else if(valores[i] == "APAGAR") {
      if(!nome.empty())
        nome.pop_back();
      resultado = 1;
    }
    else if(nome.size() < TAMANHO_MAXIMO) {
      // Nao deixa o nome comecar com espaco nem ter dois espacos seguidos.
      bool espaco_invalido = valores[i] == " " && (nome.empty() || nome.back() == ' ');
      if(!espaco_invalido)
        nome += valores[i];
      resultado = 1;
    }
  }
  return resultado;
}

void TecladoVirtual::desenhar(sf::RenderTarget& alvo, const Recursos& recursos, float agora) const {
  desenhar_painel(alvo, recursos.textura("paineis"), {PAINEL_CAMPO * 24, 0}, campo);

  sf::Vector2f meio(campo.position.x + campo.size.x / 2.f, campo.position.y + campo.size.y / 2.f);
  if(nome.empty()) {
    desenhar_texto(alvo, recursos.fonte_texto(), "SEU NOME", 30, meio, sf::Color(190, 180, 215));
  }
  else {
    // O cursor pisca duas vezes por segundo.
    bool cursor = static_cast<int>(agora * 2.f) % 2 == 0;
    std::string mostrado = nome + (cursor && nome.size() < TAMANHO_MAXIMO ? "_" : " ");
    desenhar_texto(alvo, recursos.fonte_texto(), mostrado, 30, meio, COR_CONTORNO);
  }

  for(const Botao& tecla : teclas)
    tecla.desenhar(alvo, recursos);
}
