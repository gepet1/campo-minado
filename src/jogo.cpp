#include <cmath>
#include <optional>
#include "desenho.h"
#include "jogo.h"

// Os niveis mantem as chaves da versao de terminal ("Beginner", "Medium" e "Expert"),
// assim os recordes que ja estavam no arquivo continuam valendo.
const Nivel NIVEIS[3] = {
  {"Iniciante", "Beginner", 9, 9, 10},
  {"Intermediário", "Medium", 16, 16, 40},
  {"Especialista", "Expert", 16, 30, 99}
};

const std::string ARQUIVO_RECORDES = "recordes.txt";
const std::string PASTA_ASSETS = "assets";

// Parte da tela reservada para o tabuleiro, abaixo do placar.
const sf::FloatRect AREA_TABULEIRO({40.f, 112.f}, {1200.f, 596.f});

// Posicao dos mascotes no palco do menu.
const float MASCOTE_X[6] = {110.f, 270.f, 430.f, 850.f, 1010.f, 1170.f};
const float MASCOTE_CHAO = 612.f;

// Tempo entre o fim da partida e o aparecimento da janela de resultado,
// para o jogador ver as minas aparecendo no tabuleiro.
const float ESPERA_RESULTADO = 2.f;

Jogo::Jogo(bool semente_fixa, unsigned int semente)
  : recordes(ARQUIVO_RECORDES), tela(Tela::Menu), instante_troca_tela(0.f),
    semente_fixa(semente_fixa), semente_escolhida(semente), gerador(std::random_device{}()),
    nivel(NIVEIS[0]), tab(9, 9, 10, 0),
    partida_comecou(false), partida_acabou(false), venceu(false), tempo_final(0.f),
    instante_fim(0.f), tocou_som_derrota(false), recorde_pendente(false), posicao_recorde(0),
    mouse(0.f, 0.f), estado_mouse{-1, -1, false}, apertando_tabuleiro(false), apertando_rosto(false),
    instante_tremor(-10.f), instante_pausa(-10.f), instante_despausa(-1.f),
    botao_som({{LARGURA_JANELA - 80.f, 24.f}, {56.f, 56.f}}, "", CINZA, 30, ICONE_SOM),
    area_rosto({602.f, 20.f}, {76.f, 76.f}),
    ajuste_arrastado(-1), proxima_chuva(0.f) {
  ajustes[0] = {"Linhas", 12, 2, 30, {}};
  ajustes[1] = {"Colunas", 20, 2, 30, {}};
  ajustes[2] = {"Minas", 40, 1, 12 * 20 - 1, {}};
  for(int k=0; k<6; k++)
    pulo_mascote[k] = -10.f;
}

bool Jogo::iniciar() {
  janela.create(sf::VideoMode({LARGURA_JANELA, ALTURA_JANELA}), "Campo Minado Party",
                sf::Style::Titlebar | sf::Style::Close);
  janela.setFramerateLimit(60);
  janela.setKeyRepeatEnabled(false);

  if(!recursos.carregar(PASTA_ASSETS))
    return false;

  // O icone da janela e o rosto do mascote rosa.
  sf::Image mascotes;
  if(mascotes.loadFromFile(PASTA_ASSETS + "/imagens/mascotes.png")) {
    sf::Image icone({32, 32});
    if(icone.copy(mascotes, {0, 0}, sf::IntRect({0, 0}, {32, 32})))
      janela.setIcon(icone);
  }

  recordes.carregar();
  criar_botoes();
  teclado.montar({LARGURA_JANELA / 2.f, 236.f});
  ir_para_menu();
  return true;
}

void Jogo::executar() {
  sf::Clock relogio_quadro;
  while(janela.isOpen()) {
    float dt = relogio_quadro.restart().asSeconds();
    // Se o computador travar por um instante, as animacoes nao dao um salto enorme.
    if(dt > 0.1f)
      dt = 0.1f;
    tratar_eventos();
    if(!janela.isOpen())
      break;
    atualizar(dt);
    desenhar();
  }
}

float Jogo::agora() const {
  return relogio.getElapsedTime().asSeconds();
}

void Jogo::trocar_tela(Tela nova) {
  tela = nova;
  instante_troca_tela = agora();
}

void Jogo::criar_botoes() {
  const CorBotao cores[3] = {VERDE, AMARELO, ROSA};
  for(int i=0; i<3; i++)
    botoes_menu.push_back(Botao({{470.f, 222.f + i * 64.f}, {340.f, 56.f}}, NIVEIS[i].nome, cores[i]));
  botoes_menu.push_back(Botao({{470.f, 414.f}, {340.f, 56.f}}, "Personalizado", LILAS));
  botoes_menu.push_back(Botao({{470.f, 486.f}, {166.f, 56.f}}, "Recordes", CIANO));
  botoes_menu.push_back(Botao({{644.f, 486.f}, {166.f, 56.f}}, "Sair", CINZA));

  // Botoes - e + de cada ajuste, depois Jogar e Voltar.
  for(int k=0; k<3; k++) {
    float y = 232.f + k * 92.f;
    ajustes[k].barra = sf::FloatRect({400.f, y + 30.f}, {360.f, 20.f});
    botoes_personalizado.push_back(Botao({{790.f, y + 16.f}, {48.f, 48.f}}, "-", ROSA));
    botoes_personalizado.push_back(Botao({{846.f, y + 16.f}, {48.f, 48.f}}, "+", VERDE));
  }
  botoes_personalizado.push_back(Botao({{400.f, 534.f}, {230.f, 56.f}}, "Jogar", VERDE));
  botoes_personalizado.push_back(Botao({{650.f, 534.f}, {230.f, 56.f}}, "Voltar", CINZA));

  botoes_recordes.push_back(Botao({{515.f, 548.f}, {250.f, 56.f}}, "Voltar", CINZA));

  botoes_pausa.push_back(Botao({{490.f, 386.f}, {300.f, 56.f}}, "Continuar", VERDE));
  botoes_pausa.push_back(Botao({{490.f, 452.f}, {300.f, 56.f}}, "Menu inicial", CINZA));

  botoes_fim.push_back(Botao({{384.f, 448.f}, {248.f, 56.f}}, "Jogar de novo", VERDE));
  botoes_fim.push_back(Botao({{648.f, 448.f}, {248.f, 56.f}}, "Menu inicial", CINZA));
}

// Retorna os botoes da tela atual (ou nullptr se a tela nao tiver botoes).
std::vector<Botao>* Jogo::botoes_da_tela() {
  if(tela == Tela::Menu)
    return &botoes_menu;
  if(tela == Tela::Personalizado)
    return &botoes_personalizado;
  if(tela == Tela::Recordes)
    return &botoes_recordes;
  if(tela == Tela::Pausa)
    return &botoes_pausa;
  if(resultado_visivel())
    return &botoes_fim;
  return nullptr;
}

// Solta todos os botoes da lista e retorna a posicao do que foi clicado (-1 se nenhum).
int Jogo::botao_clicado(std::vector<Botao>& botoes) {
  int clicado = -1;
  for(std::size_t i=0; i<botoes.size(); i++) {
    if(botoes[i].soltar(mouse))
      clicado = static_cast<int>(i);
  }
  if(clicado >= 0)
    recursos.tocar("botao", 60.f);
  return clicado;
}

bool Jogo::resultado_visivel() const {
  return tela == Tela::Partida && partida_acabou && !recorde_pendente
         && agora() - instante_fim > ESPERA_RESULTADO;
}

void Jogo::ir_para_menu() {
  trocar_tela(Tela::Menu);
  recursos.tocar_musica_menu();
  confete.limpar();
  apertando_tabuleiro = false;
  apertando_rosto = false;
}

void Jogo::nova_partida(const Nivel& escolhido) {
  nivel = escolhido;
  unsigned int semente = semente_fixa ? semente_escolhida : gerador();
  tab = Tabuleiro(nivel.linhas, nivel.colunas, nivel.minas, semente);
  visual.preparar(nivel.linhas, nivel.colunas, AREA_TABULEIRO);

  partida_comecou = false;
  partida_acabou = false;
  venceu = false;
  tempo_final = 0.f;
  tocou_som_derrota = false;
  recorde_pendente = false;
  posicao_recorde = 0;
  apertando_tabuleiro = false;
  apertando_rosto = false;
  instante_despausa = -1.f;
  cronometro.reset();
  confete.limpar();
  teclado.limpar();

  trocar_tela(Tela::Partida);
  recursos.tocar_musica_partida();
  recursos.tocar("apito", 40.f);
}

void Jogo::pausar() {
  if(tela != Tela::Partida || partida_acabou)
    return;
  cronometro.stop();
  recursos.pausar_musica();
  recursos.tocar("cortina", 60.f);
  apertando_tabuleiro = false;
  instante_pausa = agora();
  tela = Tela::Pausa;
}

void Jogo::continuar() {
  if(tela != Tela::Pausa)
    return;
  if(partida_comecou)
    cronometro.start();
  recursos.continuar_musica();
  recursos.tocar("cortina", 60.f);
  instante_despausa = agora();
  tela = Tela::Partida;
}

void Jogo::salvar_recorde() {
  posicao_recorde = recordes.adicionar(nivel.chave, teclado.obter_nome(), tempo_final);
  recordes.salvar();
  recorde_pendente = false;
  tela = Tela::Partida;
  confete.chover(60);
}

void Jogo::corrigir_minas_personalizado() {
  // Pelo menos uma celula precisa ficar sem mina, pois a primeira jogada e sempre segura.
  ajustes[2].maximo = ajustes[0].valor * ajustes[1].valor - 1;
  if(ajustes[2].valor > ajustes[2].maximo)
    ajustes[2].valor = ajustes[2].maximo;
  if(ajustes[2].valor < ajustes[2].minimo)
    ajustes[2].valor = ajustes[2].minimo;
}

void Jogo::jogada_revelar(int linha, int coluna) {
  int antes = tab.celulas_reveladas();
  if(!tab.revelacao(linha, coluna))
    return;

  // O cronometro so comeca no primeiro clique, quando as minas sao sorteadas.
  if(!partida_comecou) {
    partida_comecou = true;
    cronometro.start();
  }
  visual.animar_revelacao(tab, linha, coluna, agora());

  if(!tab.derrota()) {
    if(tab.celulas_reveladas() - antes > 1)
      recursos.tocar("cascata", 60.f);
    else
      recursos.tocar("clique", 70.f, true);
  }
  verificar_fim(linha, coluna);
}

void Jogo::jogada_vizinhas(int linha, int coluna) {
  int antes = tab.celulas_reveladas();
  if(!tab.revelar_vizinhas(linha, coluna))
    return;
  visual.animar_revelacao(tab, linha, coluna, agora());

  if(!tab.derrota()) {
    if(tab.celulas_reveladas() - antes > 1)
      recursos.tocar("cascata", 60.f);
    else
      recursos.tocar("clique", 70.f, true);
  }
  verificar_fim(linha, coluna);
}

void Jogo::jogada_bandeira(int linha, int coluna) {
  if(!tab.colocar_flag(linha, coluna))
    return;
  if(tab.celula(linha, coluna).verificar_flag()) {
    visual.animar_bandeira(linha, coluna, agora());
    recursos.tocar("bandeira", 70.f, true);
  }
  else {
    recursos.tocar("tirar_bandeira", 55.f);
  }
}

void Jogo::verificar_fim(int linha, int coluna) {
  if(tab.derrota()) {
    // A mina revelada e a celula clicada ou, ao revelar as vizinhas, uma delas.
    int linha_mina = linha, coluna_mina = coluna;
    for(int dl=-1; dl<=1; dl++) {
      for(int dc=-1; dc<=1; dc++) {
        int l = linha + dl, c = coluna + dc;
        if(tab.verificar_posicao(l, c) && tab.celula(l, c).esta_revelada() && tab.celula(l, c).tem_mina()) {
          linha_mina = l;
          coluna_mina = c;
        }
      }
    }
    terminar_partida(false, linha_mina, coluna_mina);
  }
  else if(tab.vitoria()) {
    terminar_partida(true, -1, -1);
  }
}

void Jogo::terminar_partida(bool vitoria, int linha, int coluna) {
  partida_acabou = true;
  venceu = vitoria;
  cronometro.stop();
  tempo_final = cronometro.getElapsedTime().asSeconds();
  instante_fim = agora();
  apertando_tabuleiro = false;
  visual.marcar_fim(vitoria, linha, coluna, instante_fim);
  recursos.parar_musica();

  if(vitoria) {
    recursos.tocar("vitoria", 80.f);
    // Dois canhoes de confete nos cantos de baixo do tabuleiro.
    sf::FloatRect area = visual.area_celulas();
    confete.explodir({area.position.x, area.position.y + area.size.y}, 70, 900.f);
    confete.explodir({area.position.x + area.size.x, area.position.y + area.size.y}, 70, 900.f);
    recorde_pendente = !nivel.chave.empty() && recordes.entra_na_lista(nivel.chave, tempo_final);
  }
  else {
    recursos.tocar("explosao", 100.f);
    instante_tremor = instante_fim;
  }
}

int Jogo::segundos_partida() const {
  if(partida_acabou)
    return static_cast<int>(tempo_final);
  return static_cast<int>(cronometro.getElapsedTime().asSeconds());
}

void Jogo::tratar_eventos() {
  // pollEvent devolve um evento por vez. O getIf devolve os dados do evento quando
  // ele e do tipo pedido, ou nullptr quando e de outro tipo.
  while(const std::optional evento = janela.pollEvent()) {
    if(evento->is<sf::Event::Closed>()) {
      janela.close();
    }
    else if(evento->is<sf::Event::FocusLost>()) {
      // Se o jogador trocar de janela no meio da partida, o jogo pausa sozinho.
      if(tela == Tela::Partida && partida_comecou && !partida_acabou)
        pausar();
    }
    else if(const auto* tecla = evento->getIf<sf::Event::KeyPressed>()) {
      tratar_tecla(tecla->code);
    }
    else if(const auto* clique = evento->getIf<sf::Event::MouseButtonPressed>()) {
      mouse = janela.mapPixelToCoords(clique->position, janela.getDefaultView());
      tratar_clique(clique->button);
    }
    else if(const auto* solto = evento->getIf<sf::Event::MouseButtonReleased>()) {
      mouse = janela.mapPixelToCoords(solto->position, janela.getDefaultView());
      tratar_soltura(solto->button);
    }
  }
}

// O teclado so serve para pausar (ESC ou P) e para voltar ao menu inicial (M).
void Jogo::tratar_tecla(sf::Keyboard::Key tecla) {
  if(tecla == sf::Keyboard::Key::Escape || tecla == sf::Keyboard::Key::P) {
    if(tela == Tela::Partida)
      pausar();
    else if(tela == Tela::Pausa)
      continuar();
  }
  else if(tecla == sf::Keyboard::Key::M) {
    bool pode_voltar = tela == Tela::Pausa || tela == Tela::Recordes || tela == Tela::Personalizado
                       || tela == Tela::NovoRecorde || (tela == Tela::Partida && partida_acabou);
    if(!pode_voltar)
      return;
    // Um recorde que ainda nao foi salvo fica com o nome digitado ate aqui.
    if(recorde_pendente || tela == Tela::NovoRecorde)
      salvar_recorde();
    ir_para_menu();
  }
}

void Jogo::tratar_clique(sf::Mouse::Button botao) {
  bool esquerdo = botao == sf::Mouse::Button::Left;
  if(esquerdo) {
    botao_som.pressionar(mouse);
    std::vector<Botao>* botoes = botoes_da_tela();
    if(botoes != nullptr) {
      for(Botao& b : *botoes)
        b.pressionar(mouse);
    }
  }

  if(tela == Tela::Menu && esquerdo) {
    // Clicar num mascote faz ele pular.
    for(int k=0; k<6; k++) {
      sf::FloatRect corpo({MASCOTE_X[k] - 48.f, MASCOTE_CHAO - 96.f}, {96.f, 96.f});
      if(corpo.contains(mouse) && agora() - pulo_mascote[k] > 0.7f) {
        pulo_mascote[k] = agora();
        recursos.tocar("pulo", 60.f, true);
      }
    }
  }
  else if(tela == Tela::Personalizado && esquerdo) {
    for(int k=0; k<3; k++) {
      // A area de clique e um pouco maior que a barra, para facilitar.
      sf::FloatRect area(ajustes[k].barra.position - sf::Vector2f(12.f, 14.f),
                         ajustes[k].barra.size + sf::Vector2f(24.f, 28.f));
      if(area.contains(mouse))
        ajuste_arrastado = k;
    }
  }
  else if(tela == Tela::NovoRecorde && esquerdo) {
    teclado.pressionar(mouse);
  }
  else if(tela == Tela::Partida) {
    if(esquerdo && area_rosto.contains(mouse)) {
      apertando_rosto = true;
      return;
    }
    int linha, coluna;
    if(partida_acabou || !visual.celula_no_ponto(mouse, linha, coluna))
      return;
    if(esquerdo)
      apertando_tabuleiro = true;   // a jogada acontece quando o botao e solto
    else if(botao == sf::Mouse::Button::Right)
      jogada_bandeira(linha, coluna);
    else if(botao == sf::Mouse::Button::Middle)
      jogada_vizinhas(linha, coluna);
  }
}

void Jogo::tratar_soltura(sf::Mouse::Button botao) {
  if(botao != sf::Mouse::Button::Left)
    return;

  if(botao_som.soltar(mouse)) {
    recursos.alternar_mudo();
    botao_som.mudar_icone(recursos.esta_mudo() ? ICONE_MUDO : ICONE_SOM);
    recursos.tocar("botao", 60.f);
  }

  if(tela == Tela::Menu) {
    int i = botao_clicado(botoes_menu);
    if(i >= 0 && i <= 2)
      nova_partida(NIVEIS[i]);
    else if(i == 3)
      trocar_tela(Tela::Personalizado);
    else if(i == 4)
      trocar_tela(Tela::Recordes);
    else if(i == 5)
      janela.close();
  }
  else if(tela == Tela::Personalizado) {
    ajuste_arrastado = -1;
    int i = botao_clicado(botoes_personalizado);
    if(i >= 0 && i < 6) {
      // Botoes em pares: o de indice par diminui e o de indice impar aumenta.
      Ajuste& a = ajustes[i / 2];
      a.valor += (i % 2 == 0) ? -1 : 1;
      if(a.valor < a.minimo)
        a.valor = a.minimo;
      if(a.valor > a.maximo)
        a.valor = a.maximo;
      corrigir_minas_personalizado();
    }
    else if(i == 6) {
      Nivel personalizado = {"Personalizado", "", ajustes[0].valor, ajustes[1].valor, ajustes[2].valor};
      nova_partida(personalizado);
    }
    else if(i == 7) {
      ir_para_menu();
    }
  }
  else if(tela == Tela::Recordes) {
    if(botao_clicado(botoes_recordes) == 0)
      ir_para_menu();
  }
  else if(tela == Tela::Pausa) {
    int i = botao_clicado(botoes_pausa);
    if(i == 0)
      continuar();
    else if(i == 1)
      ir_para_menu();
  }
  else if(tela == Tela::NovoRecorde) {
    int resultado = teclado.soltar(mouse);
    if(resultado == 1) {
      recursos.tocar("tecla", 50.f, true);
    }
    else if(resultado == 2) {
      recursos.tocar("botao", 60.f);
      salvar_recorde();
    }
  }
  else if(tela == Tela::Partida) {
    if(apertando_rosto) {
      // Clicar no rosto do mascote comeca outra partida no mesmo nivel.
      apertando_rosto = false;
      if(area_rosto.contains(mouse)) {
        recursos.tocar("botao", 60.f);
        nova_partida(nivel);
      }
      return;
    }
    if(resultado_visivel()) {
      int i = botao_clicado(botoes_fim);
      if(i == 0)
        nova_partida(nivel);
      else if(i == 1)
        ir_para_menu();
      return;
    }
    if(apertando_tabuleiro) {
      apertando_tabuleiro = false;
      int linha, coluna;
      if(!partida_acabou && visual.celula_no_ponto(mouse, linha, coluna)) {
        // Clicar num numero ja revelado abre as vizinhas, se as bandeiras estiverem certas.
        if(tab.celula(linha, coluna).esta_revelada())
          jogada_vizinhas(linha, coluna);
        else
          jogada_revelar(linha, coluna);
      }
    }
  }
}

void Jogo::atualizar(float dt) {
  mouse = janela.mapPixelToCoords(sf::Mouse::getPosition(janela), janela.getDefaultView());
  float t = agora();

  // Som curtinho quando o mouse entra em um botao.
  std::vector<Botao>* botoes = botoes_da_tela();
  if(botoes != nullptr) {
    for(Botao& b : *botoes) {
      if(b.atualizar(mouse))
        recursos.tocar("hover", 30.f);
    }
  }
  if(botao_som.atualizar(mouse))
    recursos.tocar("hover", 30.f);
  if(tela == Tela::NovoRecorde && teclado.atualizar(mouse))
    recursos.tocar("hover", 25.f);

  if(tela == Tela::Menu) {
    // A dica embaixo dos botoes muda conforme o botao que esta embaixo do mouse.
    dica_menu = "Escolha um nível e boa sorte!";
    for(int i=0; i<3; i++) {
      if(botoes_menu[i].contem(mouse)) {
        dica_menu = std::to_string(NIVEIS[i].linhas) + " × " + std::to_string(NIVEIS[i].colunas)
                    + " com " + std::to_string(NIVEIS[i].minas) + " minas";
        std::vector<Recorde> melhores = recordes.lista(NIVEIS[i].chave);
        if(!melhores.empty())
          dica_menu += "  ·  recorde: " + formatar_tempo(melhores[0].tempo);
      }
    }
    if(botoes_menu[3].contem(mouse))
      dica_menu = "Você escolhe o tamanho e quantas minas quer";
    else if(botoes_menu[4].contem(mouse))
      dica_menu = "Os 5 melhores tempos de cada nível";
    else if(botoes_menu[5].contem(mouse))
      dica_menu = "Até a próxima festa!";

    // De vez em quando cai um pouco de confete no menu.
    if(t > proxima_chuva) {
      confete.chover(2);
      proxima_chuva = t + 0.5f;
    }
  }

  // Barra deslizante sendo arrastada no nivel personalizado.
  if(tela == Tela::Personalizado && ajuste_arrastado >= 0) {
    Ajuste& a = ajustes[ajuste_arrastado];
    float fracao = (mouse.x - a.barra.position.x) / a.barra.size.x;
    if(fracao < 0.f)
      fracao = 0.f;
    if(fracao > 1.f)
      fracao = 1.f;
    a.valor = a.minimo + static_cast<int>(std::round(fracao * (a.maximo - a.minimo)));
    corrigir_minas_personalizado();
  }

  // Celula embaixo do mouse, usada para destacar e afundar as celulas.
  estado_mouse.linha = -1;
  estado_mouse.coluna = -1;
  int linha, coluna;
  if(tela == Tela::Partida && visual.celula_no_ponto(mouse, linha, coluna)) {
    estado_mouse.linha = linha;
    estado_mouse.coluna = coluna;
  }
  estado_mouse.apertando = apertando_tabuleiro;

  // Depois da explosao vem o som de derrota.
  if(tela == Tela::Partida && partida_acabou && !venceu && !tocou_som_derrota && t - instante_fim > 1.f) {
    recursos.tocar("derrota", 70.f);
    tocou_som_derrota = true;
  }

  // Com tempo de recorde, depois da comemoracao abre a tela para digitar o nome.
  if(tela == Tela::Partida && recorde_pendente && t - instante_fim > 1.8f) {
    teclado.limpar();
    tela = Tela::NovoRecorde;
    recursos.tocar("recorde", 75.f);
    confete.chover(40);
  }

  if(instante_despausa >= 0.f && t - instante_despausa > 0.4f)
    instante_despausa = -1.f;

  confete.atualizar(dt);
  nuvens.atualizar(dt);
}

void Jogo::desenhar() {
  janela.clear(COR_CONTORNO);

  // A tela treme logo depois de uma explosao.
  sf::View vista = janela.getDefaultView();
  float tempo_tremor = agora() - instante_tremor;
  if(tempo_tremor < 0.5f) {
    float forca = (1.f - tempo_tremor / 0.5f) * 12.f;
    std::uniform_real_distribution<float> sorteio(-forca, forca);
    vista.move({sorteio(gerador), sorteio(gerador)});
  }
  janela.setView(vista);

  if(tela == Tela::Menu) {
    desenhar_menu();
  }
  else if(tela == Tela::Personalizado) {
    desenhar_personalizado();
  }
  else if(tela == Tela::Recordes) {
    desenhar_recordes();
  }
  else {
    desenhar_partida();
    if(tela == Tela::Pausa)
      desenhar_pausa();
    else if(tela == Tela::NovoRecorde)
      desenhar_novo_recorde();
    else if(resultado_visivel())
      desenhar_resultado();

    // Cortina abrindo depois da pausa.
    if(tela == Tela::Partida && instante_despausa >= 0.f) {
      float fechamento = 1.f - (agora() - instante_despausa) / 0.35f;
      if(fechamento > 0.f)
        desenhar_cortina(fechamento);
    }
  }

  janela.setView(janela.getDefaultView());
  botao_som.desenhar(janela, recursos);

  // Ao trocar de tela, a nova tela surge clareando a partir de um tom escuro.
  float tempo_troca = agora() - instante_troca_tela;
  if(tempo_troca < 0.3f)
    desenhar_escurecido(static_cast<std::uint8_t>(255 * (1.f - tempo_troca / 0.3f)));

  janela.display();
}

void Jogo::desenhar_fundo(const std::string& nome) {
  sf::Sprite fundo(recursos.textura(nome));
  fundo.setScale({ESCALA, ESCALA});
  janela.draw(fundo);
  nuvens.desenhar(janela, recursos.textura("nuvens"));
}

void Jogo::desenhar_escurecido(std::uint8_t opacidade) {
  sf::RectangleShape cobertura({static_cast<float>(LARGURA_JANELA), static_cast<float>(ALTURA_JANELA)});
  cobertura.setFillColor(sf::Color(COR_CONTORNO.r, COR_CONTORNO.g, COR_CONTORNO.b, opacidade));
  janela.draw(cobertura);
}

// Painel claro com sombra, usado como janela de dialogo.
void Jogo::desenhar_janela(sf::FloatRect area) {
  const sf::Texture& paineis = recursos.textura("paineis");
  sf::FloatRect sombra(area.position + sf::Vector2f(8.f, 10.f), area.size);
  desenhar_painel(janela, paineis, {PAINEL_SOMBRA * 24, 0}, sombra);
  desenhar_painel(janela, paineis, {PAINEL_CLARO * 24, 0}, area);
}

void Jogo::desenhar_menu() {
  desenhar_fundo("fundo_menu");

  // Titulo balancando devagar.
  const sf::Texture& titulo = recursos.textura("titulo");
  sf::Vector2i tamanho(static_cast<int>(titulo.getSize().x), static_cast<int>(titulo.getSize().y));
  float x = (LARGURA_JANELA - tamanho.x * 4.f) / 2.f;
  float y = 16.f + std::sin(agora() * 2.f) * 4.f;
  desenhar_recorte(janela, titulo, sf::IntRect({0, 0}, tamanho), {x, y}, 4.f);

  desenhar_mascotes();
  confete.desenhar(janela, recursos.textura("confete"));

  for(const Botao& b : botoes_menu)
    b.desenhar(janela, recursos);

  const sf::Font& fonte = recursos.fonte_texto();
  desenhar_texto(janela, fonte, dica_menu, 20, {640.f, 564.f}, COR_BRANCO, CENTRO, 3.f);

  // Controles, escritos na frente do palco.
  const sf::Texture& icones = recursos.textura("icones");
  desenhar_recorte(janela, icones, sf::IntRect({ICONE_MOUSE_ESQ * 16, 0}, {16, 16}), {236.f, 672.f});
  desenhar_texto(janela, fonte, "revelar", 20, {274.f, 690.f}, COR_BRANCO, ESQUERDA, 3.f);
  desenhar_recorte(janela, icones, sf::IntRect({ICONE_MOUSE_DIR * 16, 0}, {16, 16}), {420.f, 672.f});
  desenhar_texto(janela, fonte, "bandeira", 20, {458.f, 690.f}, COR_BRANCO, ESQUERDA, 3.f);
  desenhar_texto(janela, fonte, "ESC ou P: pausar", 20, {640.f, 690.f}, COR_BRANCO, ESQUERDA, 3.f);
  desenhar_texto(janela, fonte, "M: menu inicial", 20, {870.f, 690.f}, COR_BRANCO, ESQUERDA, 3.f);
}

void Jogo::desenhar_mascotes() {
  const sf::Texture& mascotes = recursos.textura("mascotes");
  float t = agora();
  for(int k=0; k<6; k++) {
    // Cada mascote quica no seu proprio ritmo; quando clicado, da um pulo alto.
    float altura = std::abs(std::sin(t * 2.4f + k * 1.3f)) * 12.f;
    float tempo_pulo = t - pulo_mascote[k];
    bool pulando = tempo_pulo >= 0.f && tempo_pulo < 0.7f;
    if(pulando)
      altura += std::sin(tempo_pulo / 0.7f * 3.14159f) * 110.f;

    // A sombra no chao diminui quando o mascote sobe.
    float raio = 34.f - altura * 0.12f;
    if(raio < 12.f)
      raio = 12.f;
    sf::CircleShape sombra(raio);
    sombra.setOrigin({raio, raio});
    sombra.setScale({1.f, 0.25f});
    sombra.setPosition({MASCOTE_X[k], MASCOTE_CHAO});
    sombra.setFillColor(sf::Color(43, 29, 79, 80));
    janela.draw(sombra);

    // Quando encosta no chao, o mascote fica um pouco achatado, como gelatina.
    float achatado = (altura < 3.f) ? 0.08f * (1.f - altura / 3.f) : 0.f;
    int expressao = 0;
    if(pulando)
      expressao = 2;
    else if(std::fmod(t + k * 0.77f, 4.f) < 0.15f)
      expressao = 1;

    sf::Sprite sprite(mascotes, sf::IntRect({expressao * 32, k * 32}, {32, 32}));
    sprite.setOrigin({16.f, 32.f});
    sprite.setPosition({MASCOTE_X[k], std::round(MASCOTE_CHAO - altura)});
    sprite.setScale({3.f * (1.f + achatado), 3.f * (1.f - achatado)});
    janela.draw(sprite);
  }
}

void Jogo::desenhar_personalizado() {
  desenhar_fundo("fundo_menu");
  desenhar_janela(sf::FloatRect({340.f, 120.f}, {600.f, 500.f}));

  const sf::Font& fonte = recursos.fonte_texto();
  desenhar_texto(janela, fonte, "Nível personalizado", 40, {640.f, 176.f}, COR_ROXO);

  const sf::Color cores[3] = {COR_VERDE, COR_CIANO, COR_ROSA};
  for(int k=0; k<3; k++) {
    const Ajuste& a = ajustes[k];
    float y = 232.f + k * 92.f;
    desenhar_texto(janela, fonte, a.nome, 30, {400.f, y + 8.f}, COR_CONTORNO, ESQUERDA);
    desenhar_texto(janela, fonte, std::to_string(a.valor), 30, {760.f, y + 8.f}, COR_CONTORNO, DIREITA);

    // Barra: trilho claro, parte preenchida colorida e uma estrela para arrastar.
    sf::RectangleShape trilho(a.barra.size);
    trilho.setPosition(a.barra.position);
    trilho.setFillColor(sf::Color(205, 185, 255));
    trilho.setOutlineThickness(3.f);
    trilho.setOutlineColor(COR_CONTORNO);
    janela.draw(trilho);

    float fracao = 0.f;
    if(a.maximo > a.minimo)
      fracao = static_cast<float>(a.valor - a.minimo) / (a.maximo - a.minimo);
    sf::RectangleShape cheio({a.barra.size.x * fracao, a.barra.size.y});
    cheio.setPosition(a.barra.position);
    cheio.setFillColor(cores[k]);
    janela.draw(cheio);

    sf::Vector2f pegador(a.barra.position.x + a.barra.size.x * fracao, a.barra.position.y + a.barra.size.y / 2.f);
    desenhar_no_centro(janela, recursos.textura("icones"), sf::IntRect({ICONE_ESTRELA * 16, 0}, {16, 16}), pegador);
  }

  int celulas = ajustes[0].valor * ajustes[1].valor;
  int porcentagem = static_cast<int>(std::round(100.f * ajustes[2].valor / celulas));
  std::string resumo = std::to_string(celulas) + " células, " + std::to_string(porcentagem) + "% com mina";
  desenhar_texto(janela, fonte, resumo, 20, {640.f, 506.f}, COR_ROXO);

  for(const Botao& b : botoes_personalizado)
    b.desenhar(janela, recursos);
}

void Jogo::desenhar_recordes() {
  desenhar_fundo("fundo_menu");
  desenhar_janela(sf::FloatRect({120.f, 80.f}, {1040.f, 550.f}));

  const sf::Font& fonte = recursos.fonte_texto();
  const sf::Texture& icones = recursos.textura("icones");
  desenhar_texto(janela, fonte, "Recordes", 40, {640.f, 134.f}, COR_ROXO);
  desenhar_no_centro(janela, icones, sf::IntRect({ICONE_TROFEU * 16, 0}, {16, 16}), {500.f, 134.f}, 3.f);
  desenhar_no_centro(janela, icones, sf::IntRect({ICONE_TROFEU * 16, 0}, {16, 16}), {780.f, 134.f}, 3.f);

  const sf::Color cores[3] = {sf::Color(50, 160, 60), sf::Color(220, 100, 30), sf::Color(214, 70, 140)};
  for(int i=0; i<3; i++) {
    float centro = 300.f + i * 340.f;
    desenhar_texto(janela, fonte, NIVEIS[i].nome, 30, {centro, 200.f}, cores[i]);

    std::vector<Recorde> lista = recordes.lista(NIVEIS[i].chave);
    for(int r=0; r<Recordes::MAXIMO; r++) {
      float y = 254.f + r * 54.f;
      // Faixas alternadas para facilitar a leitura.
      sf::RectangleShape faixa({300.f, 44.f});
      faixa.setPosition({centro - 150.f, y - 22.f});
      faixa.setFillColor(r % 2 == 0 ? sf::Color(255, 232, 191) : sf::Color(255, 243, 214));
      janela.draw(faixa);

      desenhar_texto(janela, fonte, std::to_string(r + 1) + "º", 20, {centro - 136.f, y}, COR_ROXO, ESQUERDA);
      if(r < static_cast<int>(lista.size())) {
        desenhar_texto(janela, fonte, lista[r].nome, 20, {centro - 96.f, y}, COR_CONTORNO, ESQUERDA);
        desenhar_texto(janela, fonte, formatar_tempo(lista[r].tempo), 20, {centro + 138.f, y}, COR_CONTORNO, DIREITA);
      }
      else {
        desenhar_texto(janela, fonte, "---", 20, {centro - 96.f, y}, sf::Color(170, 160, 200), ESQUERDA);
      }
    }
  }

  for(const Botao& b : botoes_recordes)
    b.desenhar(janela, recursos);
}

void Jogo::desenhar_partida() {
  desenhar_fundo("fundo_partida");
  visual.desenhar(janela, tab, recursos, agora(), estado_mouse);
  desenhar_barra_superior();
  confete.desenhar(janela, recursos.textura("confete"));
}

void Jogo::desenhar_barra_superior() {
  const sf::Texture& paineis = recursos.textura("paineis");
  const sf::Texture& icones = recursos.textura("icones");
  const sf::Texture& digitos = recursos.textura("digitos");
  const sf::Font& fonte = recursos.fonte_texto();

  // Minas que faltam marcar (minas menos bandeiras).
  desenhar_painel(janela, paineis, {PAINEL_ESCURO * 24, 0}, sf::FloatRect({420.f, 28.f}, {160.f, 60.f}));
  desenhar_recorte(janela, icones, sf::IntRect({ICONE_BOMBA * 16, 0}, {16, 16}), {434.f, 42.f});
  desenhar_placar(janela, digitos, tab.minas_faltando(), 3, {494.f, 42.f}, COR_ROSA);

  // Rosto do mascote: muda de expressao e serve de botao para recomecar.
  int estado = 0;
  if(apertando_rosto && area_rosto.contains(mouse))
    estado = 2;
  else if(area_rosto.contains(mouse))
    estado = 1;
  desenhar_painel(janela, recursos.textura("botoes"), {estado * 24, AMARELO * 24}, area_rosto);

  int expressao = 0;
  if(partida_acabou)
    expressao = venceu ? 3 : 4;
  else if(apertando_tabuleiro)
    expressao = 2;
  else if(std::fmod(agora(), 3.5f) < 0.12f)
    expressao = 1;
  float descida = (estado == 2) ? 6.f : 0.f;
  desenhar_no_centro(janela, recursos.textura("mascotes"), sf::IntRect({expressao * 32, 0}, {32, 32}),
                     {640.f, 54.f + descida});

  // Tempo de partida, em segundos.
  desenhar_painel(janela, paineis, {PAINEL_ESCURO * 24, 0}, sf::FloatRect({700.f, 28.f}, {160.f, 60.f}));
  desenhar_recorte(janela, icones, sf::IntRect({ICONE_RELOGIO * 16, 0}, {16, 16}), {714.f, 42.f});
  desenhar_placar(janela, digitos, segundos_partida(), 3, {774.f, 42.f}, COR_CIANO);

  std::string detalhes = std::to_string(nivel.linhas) + " × " + std::to_string(nivel.colunas)
                         + "  ·  " + std::to_string(nivel.minas) + " minas";
  desenhar_texto(janela, fonte, nivel.nome, 30, {28.f, 42.f}, COR_BRANCO, ESQUERDA, 3.f);
  desenhar_texto(janela, fonte, detalhes, 20, {28.f, 76.f}, COR_BRANCO, ESQUERDA, 3.f);
  desenhar_texto(janela, fonte, "ESC: pausar", 20, {1256.f, 104.f}, COR_BRANCO, DIREITA, 3.f);
}

void Jogo::desenhar_resultado() {
  // O fundo escurece aos poucos quando a janela de resultado aparece.
  float t = agora() - instante_fim - ESPERA_RESULTADO;
  float entrada = (t < 0.25f) ? t / 0.25f : 1.f;
  desenhar_escurecido(static_cast<std::uint8_t>(110 * entrada));
  desenhar_janela(sf::FloatRect({360.f, 188.f}, {560.f, 344.f}));

  const sf::Font& fonte = recursos.fonte_texto();
  if(venceu)
    desenhar_texto(janela, fonte, "VITÓRIA!", 60, {640.f, 248.f}, COR_AMARELO, CENTRO, 4.f);
  else
    desenhar_texto(janela, fonte, "KABUM!", 60, {640.f, 248.f}, COR_ROSA, CENTRO, 4.f);

  desenhar_no_centro(janela, recursos.textura("mascotes"), sf::IntRect({(venceu ? 3 : 4) * 32, 0}, {32, 32}),
                     {450.f, 360.f}, 3.f);

  std::string linha1, linha2;
  if(venceu) {
    linha1 = "Tempo: " + formatar_tempo(tempo_final);
    std::vector<Recorde> melhores = recordes.lista(nivel.chave);
    if(posicao_recorde > 0)
      linha2 = "Novo recorde: " + std::to_string(posicao_recorde) + "º lugar!";
    else if(nivel.chave.empty())
      linha2 = "O nível personalizado não tem recordes";
    else if(!melhores.empty())
      linha2 = "Melhor tempo do nível: " + formatar_tempo(melhores[0].tempo);
  }
  else {
    int seguras = tab.num_linhas() * tab.num_colunas() - tab.total_minas();
    linha1 = "Você achou uma mina!";
    linha2 = "Abriu " + std::to_string(tab.celulas_reveladas() - 1) + " de "
             + std::to_string(seguras) + " células seguras";
  }
  desenhar_texto(janela, fonte, linha1, 30, {522.f, 340.f}, COR_CONTORNO, ESQUERDA);
  desenhar_texto(janela, fonte, linha2, 20, {522.f, 384.f}, COR_ROXO, ESQUERDA);

  for(const Botao& b : botoes_fim)
    b.desenhar(janela, recursos);
}

void Jogo::desenhar_cortina(float fechamento) {
  // O movimento comeca rapido e termina devagar.
  float p = 1.f - (1.f - fechamento) * (1.f - fechamento) * (1.f - fechamento);
  const sf::Texture& cortina = recursos.textura("cortina");
  float largura = cortina.getSize().x * ESCALA;

  sf::Sprite esquerda(cortina);
  esquerda.setScale({ESCALA, ESCALA});
  esquerda.setPosition({std::round(-largura + p * largura), 0.f});
  janela.draw(esquerda);

  // A metade direita e a mesma imagem espelhada (escala negativa no eixo x).
  sf::Sprite direita(cortina);
  direita.setScale({-ESCALA, ESCALA});
  direita.setPosition({std::round(LARGURA_JANELA + largura - p * largura), 0.f});
  janela.draw(direita);
}

void Jogo::desenhar_pausa() {
  float fechamento = (agora() - instante_pausa) / 0.35f;
  if(fechamento > 1.f)
    fechamento = 1.f;
  desenhar_cortina(fechamento);
  if(fechamento < 1.f)
    return;

  desenhar_janela(sf::FloatRect({420.f, 186.f}, {440.f, 346.f}));
  const sf::Font& fonte = recursos.fonte_texto();
  desenhar_texto(janela, fonte, "PAUSADO", 60, {640.f, 246.f}, COR_AMARELO, CENTRO, 4.f);
  desenhar_texto(janela, fonte, "ESC ou P: continuar", 20, {640.f, 310.f}, COR_CONTORNO);
  desenhar_texto(janela, fonte, "M: menu inicial", 20, {640.f, 342.f}, COR_CONTORNO);
  for(const Botao& b : botoes_pausa)
    b.desenhar(janela, recursos);
}

void Jogo::desenhar_novo_recorde() {
  desenhar_escurecido(140);
  desenhar_janela(sf::FloatRect({290.f, 96.f}, {700.f, 556.f}));

  const sf::Font& fonte = recursos.fonte_texto();
  const sf::Texture& icones = recursos.textura("icones");
  desenhar_no_centro(janela, icones, sf::IntRect({ICONE_TROFEU * 16, 0}, {16, 16}), {400.f, 150.f}, 3.f);
  desenhar_no_centro(janela, icones, sf::IntRect({ICONE_TROFEU * 16, 0}, {16, 16}), {880.f, 150.f}, 3.f);
  desenhar_texto(janela, fonte, "NOVO RECORDE!", 40, {640.f, 150.f}, COR_AMARELO, CENTRO, 3.f);
  desenhar_texto(janela, fonte, nivel.nome + "  ·  " + formatar_tempo(tempo_final), 30, {640.f, 200.f}, COR_ROXO);

  teclado.desenhar(janela, recursos, agora());
  desenhar_texto(janela, fonte, "Clique nas letras e depois em OK", 20, {640.f, 610.f}, COR_ROXO);
}
