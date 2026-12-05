#ifndef Desenho_h
#define Desenho_h

#include <SFML/Graphics.hpp>
#include <string>

// Tamanho da janela do jogo, em pixels.
const unsigned int LARGURA_JANELA = 1280;
const unsigned int ALTURA_JANELA = 720;

// Cada pixel das imagens vira um quadrado de ESCALA x ESCALA pixels na tela.
const float ESCALA = 2.f;

// Cores usadas nos textos e nos desenhos feitos pelo programa.
const sf::Color COR_CONTORNO(43, 29, 79);
const sf::Color COR_BRANCO(255, 255, 255);
const sf::Color COR_CREME(255, 243, 214);
const sf::Color COR_ROSA(255, 110, 170);
const sf::Color COR_AMARELO(255, 210, 63);
const sf::Color COR_CIANO(62, 220, 230);
const sf::Color COR_VERDE(110, 220, 90);
const sf::Color COR_LILAS(160, 125, 255);
const sf::Color COR_LARANJA(255, 150, 60);
const sf::Color COR_VERMELHO(255, 77, 94);
const sf::Color COR_ROXO(74, 50, 153);

// Linha de cada cor na imagem botoes.png.
enum CorBotao { VERDE, AMARELO, ROSA, LILAS, CIANO, LARANJA, AZUL, CINZA };

// Posicao de cada desenho na imagem paineis.png.
enum TipoPainel { PAINEL_CLARO, PAINEL_ESCURO, PAINEL_CAMPO, PAINEL_SOMBRA };

// Posicao de cada desenho na imagem icones.png.
enum Icone { ICONE_BOMBA, ICONE_RELOGIO, ICONE_SOM, ICONE_MUDO, ICONE_TROFEU,
             ICONE_ESTRELA, ICONE_MOUSE_ESQ, ICONE_MOUSE_DIR, SEM_ICONE };

enum Alinhamento { ESQUERDA, CENTRO, DIREITA };

// Converte um texto escrito em UTF-8 (com acentos) para o formato de texto do SFML.
sf::String texto_utf8(const std::string& texto);

// Desenha um pedaco de uma imagem, ampliado pela escala.
void desenhar_recorte(sf::RenderTarget& alvo, const sf::Texture& textura, sf::IntRect recorte,
                      sf::Vector2f posicao, float escala = ESCALA, sf::Color cor = sf::Color::White);

// Desenha um pedaco de uma imagem com o centro no ponto indicado.
void desenhar_no_centro(sf::RenderTarget& alvo, const sf::Texture& textura, sf::IntRect recorte,
                        sf::Vector2f centro, float escala = ESCALA, sf::Color cor = sf::Color::White);

// Desenha um texto. A posicao indica a altura do meio do texto e, na horizontal,
// o lado escolhido no alinhamento.
void desenhar_texto(sf::RenderTarget& alvo, const sf::Font& fonte, const std::string& texto,
                    unsigned int tamanho, sf::Vector2f posicao, sf::Color cor,
                    Alinhamento alinhamento = CENTRO, float contorno = 0.f,
                    sf::Color cor_contorno = COR_CONTORNO);

// Desenha um painel de qualquer tamanho a partir de um desenho de 24x24 pixels.
// Os cantos sao copiados sem deformar, e as bordas e o meio sao esticados.
void desenhar_painel(sf::RenderTarget& alvo, const sf::Texture& textura, sf::Vector2i origem,
                     sf::FloatRect destino, float escala = ESCALA);

// Desenha um numero inteiro com os digitos de placar (estilo painel de LED).
void desenhar_placar(sf::RenderTarget& alvo, const sf::Texture& digitos, int valor, int casas,
                     sf::Vector2f posicao, sf::Color cor, float escala = ESCALA);

// Escreve um tempo em segundos com uma casa decimal e virgula. Exemplo: 12,5 s
std::string formatar_tempo(double segundos);

#endif
