#include <iostream>
#include "recursos.h"

const char* NOMES_TEXTURAS[] = {
  "pecas", "mascotes", "botoes", "paineis", "digitos", "icones", "explosao", "confete",
  "lampadas", "titulo", "fundo_menu", "fundo_partida", "nuvens", "cortina"
};

const char* NOMES_SONS[] = {
  "clique", "cascata", "bandeira", "tirar_bandeira", "explosao", "derrota", "vitoria",
  "botao", "hover", "cortina", "recorde", "tecla", "pulo", "apito"
};

// Quantidade maxima de efeitos tocando ao mesmo tempo.
const std::size_t MAXIMO_SONS = 24;

const float VOLUME_MUSICA = 45.f;

Recursos::Recursos() : musica_atual(nullptr), mudo(false), gerador(std::random_device{}()) {}

bool Recursos::carregar(const std::string& pasta) {
  bool tudo_certo = true;

  for(const char* nome : NOMES_TEXTURAS) {
    if(!texturas[nome].loadFromFile(pasta + "/imagens/" + nome + ".png")) {
      std::cerr << "Erro ao abrir a imagem " << nome << ".png\n";
      tudo_certo = false;
    }
  }

  for(const char* nome : NOMES_SONS) {
    if(!sons[nome].loadFromFile(pasta + "/sons/" + nome + ".wav")) {
      std::cerr << "Erro ao abrir o som " << nome << ".wav\n";
      tudo_certo = false;
    }
  }

  if(!fonte.openFromFile(pasta + "/fonte/PixelifySans-Bold.ttf")) {
    std::cerr << "Erro ao abrir a fonte\n";
    tudo_certo = false;
  }
  // Sem suavizacao, as letras da fonte de pixel ficam nitidas.
  fonte.setSmooth(false);

  if(!musica_menu.openFromFile(pasta + "/sons/musica_menu.ogg") ||
     !musica_partida.openFromFile(pasta + "/sons/musica_partida.ogg")) {
    std::cerr << "Erro ao abrir as musicas\n";
    tudo_certo = false;
  }
  musica_menu.setLooping(true);
  musica_partida.setLooping(true);
  musica_menu.setVolume(VOLUME_MUSICA);
  musica_partida.setVolume(VOLUME_MUSICA);

  return tudo_certo;
}

const sf::Texture& Recursos::textura(const std::string& nome) const {
  return texturas.at(nome);
}

const sf::Font& Recursos::fonte_texto() const {
  return fonte;
}

void Recursos::tocar(const std::string& nome, float volume, bool variar_tom) {
  // Tira da lista os efeitos que ja terminaram.
  for(auto it = tocando.begin(); it != tocando.end(); ) {
    if(it->getStatus() == sf::Sound::Status::Stopped)
      it = tocando.erase(it);
    else
      ++it;
  }
  // Se houver efeitos demais, o mais antigo e interrompido.
  if(tocando.size() >= MAXIMO_SONS)
    tocando.pop_front();

  tocando.emplace_back(sons.at(nome));
  sf::Sound& som = tocando.back();
  som.setVolume(volume);
  if(variar_tom) {
    std::uniform_real_distribution<float> tom(0.9f, 1.12f);
    som.setPitch(tom(gerador));
  }
  som.play();
}

// Para a musica atual e comeca a nova do inicio, se ela ainda nao estiver tocando.
void Recursos::trocar_musica(sf::Music& nova) {
  if(musica_atual == &nova && nova.getStatus() == sf::Music::Status::Playing)
    return;
  if(musica_atual != nullptr)
    musica_atual->stop();
  musica_atual = &nova;
  musica_atual->play();
}

void Recursos::tocar_musica_menu() {
  trocar_musica(musica_menu);
}

void Recursos::tocar_musica_partida() {
  // A musica da partida sempre recomeca do inicio.
  if(musica_atual != nullptr)
    musica_atual->stop();
  musica_atual = &musica_partida;
  musica_atual->play();
}

void Recursos::parar_musica() {
  if(musica_atual != nullptr)
    musica_atual->stop();
}

void Recursos::pausar_musica() {
  if(musica_atual != nullptr && musica_atual->getStatus() == sf::Music::Status::Playing)
    musica_atual->pause();
}

void Recursos::continuar_musica() {
  if(musica_atual != nullptr && musica_atual->getStatus() == sf::Music::Status::Paused)
    musica_atual->play();
}

void Recursos::alternar_mudo() {
  mudo = !mudo;
  // O volume global vale para todos os efeitos e musicas de uma vez.
  sf::Listener::setGlobalVolume(mudo ? 0.f : 100.f);
}

bool Recursos::esta_mudo() const {
  return mudo;
}
