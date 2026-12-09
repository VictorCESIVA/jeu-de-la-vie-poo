#pragma once

#include "Cellule.h"
#include "Regle.h"

#include <cstddef>
#include <vector>

class Grille {
    int lignes_;
    int colonnes_;
    bool torique_ = false;
    std::vector<Cellule> cellules_;

    int compterVoisinesVivantes(int ligne, int colonne) const;
    std::size_t indice(int ligne, int colonne) const;
    void verifierCoordonnees(int ligne, int colonne) const;
    void calculerEtatsSuivants(const Regle& regle, int ligneDebut, int ligneFin,
                               std::vector<unsigned char>& prochainsEtats) const;
    static void executerTranche(const Grille* grille, const Regle* regle,
                                int ligneDebut, int ligneFin,
                                std::vector<unsigned char>* prochainsEtats);

public:
    Grille(int lignes, int colonnes, const std::vector<int>& etats);

    int lignes() const;
    int colonnes() const;
    int compterVivantes() const;
    bool estVivante(int ligne, int colonne) const;
    bool estObstacle(int ligne, int colonne) const;
    bool estTorique() const;
    void definirTorique(bool torique);

    void modifierCellule(int ligne, int colonne, bool vivante);
    void basculerCellule(int ligne, int colonne);
    void modifierObstacle(int ligne, int colonne, bool obstacle);
    void basculerObstacle(int ligne, int colonne);
    void remplirAleatoire(double probabiliteVivante = 0.3);
    void effacer();

    bool evoluer(const Regle& regle);
    bool aMemesEtats(const Grille& autre) const;
};
