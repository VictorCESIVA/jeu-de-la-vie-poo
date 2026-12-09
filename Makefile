CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic -pthread -Iinclude
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system

# PREFIX=/chemin/vers/sfml pour une installation locale, sans sudo.
PREFIX ?=
ifneq ($(PREFIX),)
CXXFLAGS += -I$(PREFIX)/include
LDFLAGS += -L$(PREFIX)/lib -Wl,--disable-new-dtags -Wl,-rpath,$(PREFIX)/lib
endif

CIBLE = jeu_de_la_vie
SOURCES = src/main.cpp src/EtatCellule.cpp src/Cellule.cpp src/Regle.cpp src/Motif.cpp \
          src/Grille.cpp src/Grille3D.cpp src/Jeu.cpp src/FichierGrille.cpp \
          src/ModeConsole.cpp src/ModeGraphique.cpp src/VueGrille2D.cpp \
          src/PanneauControle.cpp src/PopUpAccueil.cpp src/Rendu3D.cpp src/StyleUi.cpp \
          tests/Tests.cpp tests/TestsFichiers.cpp tests/TestsExtensions.cpp
ENTETES = include/EtatCellule.h include/Cellule.h include/Regle.h include/Motif.h \
          include/Grille.h include/Grille3D.h include/Jeu.h include/FichierGrille.h \
          include/ModeConsole.h include/ModeGraphique.h include/VueGrille2D.h \
          include/PanneauControle.h include/PopUpAccueil.h include/Rendu3D.h \
          include/StyleUi.h include/Tests.h include/TestsFichiers.h include/TestsExtensions.h

.PHONY: all test clean

all: $(CIBLE)

$(CIBLE): $(SOURCES) $(ENTETES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@ $(LDFLAGS) $(LDLIBS)

test: $(CIBLE)
	./$(CIBLE) --test

clean:
	$(RM) $(CIBLE)
