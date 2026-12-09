#pragma once

#include "Regle.h"

#include <cstddef>
#include <vector>

class Grille3D {
    int taille_;
    bool torique_ = false;
    std::vector<unsigned char> cellules_;
    std::vector<unsigned char> initiale_;
    int iteration_ = 0;
    bool stable_ = false;

    std::size_t indice(int x, int y, int z) const;
    void verifierCoordonnees(int x, int y, int z) const;
    void remplirCoeur(unsigned int graine, double probabilite);

public:
    explicit Grille3D(int taille = 12);

    int taille() const;
    int iteration() const;
    bool estStable() const;
    bool estTorique() const;
    bool estVivante(int x, int y, int z) const;

    void modifierCellule(int x, int y, int z, bool vivante);
    void definirTorique(bool torique);

    int compterVivantes() const;
    int compterVoisinesVivantes(int x, int y, int z) const;

    void iterer(const Regle& regle);
    void effacer();
    void remplirAleatoire(double probabilite = 0.20);
    void chargerDemo();
    void reinitialiser();
};
