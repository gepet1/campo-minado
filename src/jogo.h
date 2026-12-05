#ifndef Jogo_h
#define Jogo_h

#include <SFML/Graphics.hpp>
#include <random>
#include <string>
#include <vector>
#include "botao.h"
#include "efeitos.h"
#include "recordes.h"
#include "recursos.h"
#include "tabuleiro.h"
#include "tabuleiro_visual.h"
#include "teclado_virtual.h"

struct Nivel {
  std::string nome;     // nome mostrado na tela
  std::string chave;    // nome usado no arquivo de recordes (vazio no nivel personalizado)
  int linhas;
  int colunas;
  int minas;
};

// Telas do jogo. A tela Partida tambem mostra o resultado quando a partida acaba.
enum class Tela { Menu, Personalizado, Recordes, Partida, Pausa, NovoRecorde };

// Um valor do nivel personalizado, escolhido com uma barra deslizante.
struct Ajuste {
  std::string nome;
  int valor;
  int minimo;
  int maximo;
  sf::FloatRect barra;
};

class Jogo {
private:
  sf::RenderWindow janela;
  Recursos recursos;
  Recordes recordes;
  Tela tela;

  sf::Clock relogio;          // tempo desde que o programa abriu, usado nas animacoes
  sf::Clock cronometro;       // tempo da partida (fica parado durante a pausa)
  float instante_troca_tela;

  bool semente_fixa;
  unsigned int semente_escolhida;
  std::mt19937 gerador;

  Nivel nivel;
  Tabuleiro tab;
  TabuleiroVisual visual;
  bool partida_comecou;       // o primeiro clique no tabuleiro ja aconteceu
  bool partida_acabou;
  bool venceu;
  float tempo_final;
  float instante_fim;
  bool tocou_som_derrota;
  bool recorde_pendente;      // venceu com tempo de recorde e ainda falta digitar o nome
  int posicao_recorde;        // lugar alcancado na lista de recordes (0 se nao entrou)

  sf::Vector2f mouse;
  EstadoMouse estado_mouse;
  bool apertando_tabuleiro;
  bool apertando_rosto;
  float instante_tremor;
  float instante_pausa;       // quando a cortina comecou a fechar
  float instante_despausa;    // quando a cortina comecou a abrir (-1 quando ja abriu)

  std::vector<Botao> botoes_menu;
  std::vector<Botao> botoes_personalizado;
  std::vector<Botao> botoes_recordes;
  std::vector<Botao> botoes_pausa;
  std::vector<Botao> botoes_fim;
  Botao botao_som;
  sf::FloatRect area_rosto;
  std::string dica_menu;

  Ajuste ajustes[3];          // linhas, colunas e minas do nivel personalizado
  int ajuste_arrastado;       // barra que esta sendo arrastada (-1 se nenhuma)

  TecladoVirtual teclado;
  Confete confete;
  Nuvens nuvens;
  float pulo_mascote[6];      // instante do ultimo pulo de cada mascote do menu
  float proxima_chuva;        // quando cai o proximo punhado de confete no menu

  float agora() const;
  void trocar_tela(Tela nova);
  void criar_botoes();
  std::vector<Botao>* botoes_da_tela();
  int botao_clicado(std::vector<Botao>& botoes);
  bool resultado_visivel() const;

  void ir_para_menu();
  void nova_partida(const Nivel& escolhido);
  void pausar();
  void continuar();
  void salvar_recorde();
  void corrigir_minas_personalizado();

  void jogada_revelar(int linha, int coluna);
  void jogada_vizinhas(int linha, int coluna);
  void jogada_bandeira(int linha, int coluna);
  void verificar_fim(int linha, int coluna);
  void terminar_partida(bool vitoria, int linha, int coluna);
  int segundos_partida() const;

  void tratar_eventos();
  void tratar_tecla(sf::Keyboard::Key tecla);
  void tratar_clique(sf::Mouse::Button botao);
  void tratar_soltura(sf::Mouse::Button botao);
  void atualizar(float dt);

  void desenhar();
  void desenhar_fundo(const std::string& nome);
  void desenhar_menu();
  void desenhar_mascotes();
  void desenhar_personalizado();
  void desenhar_recordes();
  void desenhar_partida();
  void desenhar_barra_superior();
  void desenhar_resultado();
  void desenhar_cortina(float fechamento);
  void desenhar_pausa();
  void desenhar_novo_recorde();
  void desenhar_escurecido(std::uint8_t opacidade);
  void desenhar_janela(sf::FloatRect area);

public:
  Jogo(bool semente_fixa, unsigned int semente);

  // Abre a janela e carrega os arquivos do jogo. Retorna false se algum arquivo faltar.
  bool iniciar();
  void executar();
};

#endif
