#pragma once

#include "Grille3D.h"

#include <SFML/Graphics.hpp>

class Rendu3D {
    float angleY_ = 0.65f;
    float angleX_ = 0.45f;
    float distance_ = 22.0f;
    bool rotationAuto_ = true;

public:
    void tourner(float deltaX, float deltaY);
    void zoomer(float deltaMolette);
    void basculerRotationAuto();
    bool rotationAuto() const;
    void mettreAJour(float dtSecondes);

    void afficher(sf::RenderWindow& fenetre, const Grille3D& grille,
                  const sf::FloatRect& zone) const;
};
