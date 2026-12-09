#pragma once

#include "Grille.h"
#include "Motif.h"

#include <SFML/Graphics.hpp>

// Gère le rendu 2D de la grille via un sf::VertexArray unique,
// l'aperçu fantôme au survol et la conversion position souris -> (ligne, colonne).
class VueGrille2D {
    sf::VertexArray cellules_{sf::Quads};
    float tailleCellule_ = 16.0f;
    float origineX_ = 0.0f;
    float origineY_ = 0.0f;
    float largeurZone_ = 660.0f;
    float hauteurZone_ = 640.0f;
    bool afficherQuadrillage_ = true;

public:
    void calculerGeometrie(const Grille& grille, float hauteurMin);
    void reconstruire(const Grille& grille);
    void basculerQuadrillage(const Grille& grille);

    float largeurZone() const;
    float hauteurZone() const;
    bool afficherQuadrillage() const;

    bool celluleSousSouris(const Grille& grille, sf::Vector2f position,
                           int& ligne, int& colonne) const;

    void afficher(sf::RenderWindow& fenetre, const Grille& grille);
    void afficherApercuSurvol(sf::RenderWindow& fenetre, const Grille& grille,
                              sf::Vector2f positionSouris, bool outilObstacle,
                              const Motif* motifSelectionne) const;
};
