CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic -pthread
LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system

# PREFIX=/chemin/vers/sfml pour une installation locale, sans sudo.
PREFIX ?=
ifneq ($(PREFIX),)
CXXFLAGS += -I$(PREFIX)/include
LDFLAGS += -L$(PREFIX)/lib -Wl,--disable-new-dtags -Wl,-rpath,$(PREFIX)/lib
endif

CIBLE = jeu_de_la_vie
SOURCES = main.cpp EtatCellule.cpp Cellule.cpp Regle.cpp Motif.cpp Grille.cpp Grille3D.cpp \
          Jeu.cpp FichierGrille.cpp ModeConsole.cpp ModeGraphique.cpp VueGrille2D.cpp \
          PanneauControle.cpp PopUpAccueil.cpp Rendu3D.cpp StyleUi.cpp Tests.cpp \
          TestsFichiers.cpp TestsExtensions.cpp
ENTETES = EtatCellule.h Cellule.h Regle.h Motif.h Grille.h Grille3D.h \
          Jeu.h FichierGrille.h ModeConsole.h ModeGraphique.h VueGrille2D.h \
          PanneauControle.h PopUpAccueil.h Rendu3D.h StyleUi.h Tests.h TestsFichiers.h \
          TestsExtensions.h

.PHONY: all test clean

all: $(CIBLE)

$(CIBLE): $(SOURCES) $(ENTETES)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $@ $(LDFLAGS) $(LDLIBS)

test: $(CIBLE)
	./$(CIBLE) --test

clean:
	$(RM) $(CIBLE)
