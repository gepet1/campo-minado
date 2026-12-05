CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra
DEBUGFLAGS = -g -fsanitize=address,undefined
# O -L/usr/local/lib faz o SFML 3 compilado no proprio computador ser encontrado
# antes de um SFML 2 antigo que tenha sido instalado pelo apt.
SFML = -L/usr/local/lib -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system

# Regras do jogo (nao dependem do SFML, por isso os testes rodam sem ele)
LOGICA = src/celula.cpp src/tabuleiro.cpp src/recordes.cpp
# Parte grafica, feita com SFML
INTERFACE = src/recursos.cpp src/desenho.cpp src/botao.cpp src/efeitos.cpp \
            src/tabuleiro_visual.cpp src/teclado_virtual.cpp src/jogo.cpp
FONTES = $(LOGICA) $(INTERFACE)
CABECALHOS = $(wildcard src/*.h)
EXEC = campo-minado

all: $(EXEC)

$(EXEC): $(FONTES) src/main.cpp $(CABECALHOS)
	$(CXX) $(CXXFLAGS) $(FONTES) src/main.cpp -o $(EXEC) $(SFML)

run: $(EXEC)
	./$(EXEC)

debug:
	$(CXX) $(CXXFLAGS) $(DEBUGFLAGS) $(FONTES) src/main.cpp -o $(EXEC)-debug $(SFML)

test:
	$(CXX) $(CXXFLAGS) -Isrc $(LOGICA) testes/teste_tabuleiro.cpp -o teste
	./teste

experimento:
	$(CXX) $(CXXFLAGS) -O2 -Isrc src/celula.cpp src/tabuleiro.cpp experimento.cpp -o experimento
	./experimento

clean:
	rm -f $(EXEC) $(EXEC)-debug teste experimento

.PHONY: all run debug test experimento clean
