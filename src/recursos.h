#ifndef Recursos_h
#define Recursos_h

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <list>
#include <map>
#include <random>
#include <string>

// Guarda tudo o que o jogo carrega do disco: imagens, fonte, efeitos sonoros e musicas.
// Os arquivos sao lidos uma unica vez, no inicio do programa.
class Recursos {
private:
  std::map<std::string, sf::Texture> texturas;
  std::map<std::string, sf::SoundBuffer> sons;
  std::list<sf::Sound> tocando;   // efeitos que estao tocando agora
  sf::Font fonte;
  sf::Music musica_menu;
  sf::Music musica_partida;
  sf::Music* musica_atual;        // nullptr quando nenhuma musica foi escolhida
  bool mudo;
  std::mt19937 gerador;

  void trocar_musica(sf::Music& nova);

public:
  Recursos();

  // Carrega todos os arquivos da pasta indicada. Retorna false se algum faltar.
  bool carregar(const std::string& pasta);

  const sf::Texture& textura(const std::string& nome) const;
  const sf::Font& fonte_texto() const;

  // Toca um efeito sonoro. Com variar_tom, cada repeticao sai um pouco mais grave ou mais aguda.
  void tocar(const std::string& nome, float volume = 100.f, bool variar_tom = false);

  void tocar_musica_menu();
  void tocar_musica_partida();
  void parar_musica();
  void pausar_musica();
  void continuar_musica();

  void alternar_mudo();
  bool esta_mudo() const;
};

#endif
