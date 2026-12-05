#include <iostream>
#include <sstream>
#include "jogo.h"

// Se um numero for passado na linha de comando (ex.: ./campo-minado 42),
// ele e usado como semente, e as minas saem sempre nas mesmas posicoes.
int main(int argc, char* argv[]) {
  bool semente_fixa = false;
  unsigned int semente_escolhida = 0;
  if(argc>1) {
    std::istringstream argumento(argv[1]);
    if(argumento >> semente_escolhida)
      semente_fixa = true;
  }

  Jogo jogo(semente_fixa, semente_escolhida);
  if(!jogo.iniciar()) {
    std::cerr << "Nao foi possivel carregar os arquivos da pasta assets.\n"
              << "Rode o jogo de dentro da pasta do projeto (por exemplo, com make run).\n";
    return 1;
  }
  jogo.executar();
  return 0;
}
