#pragma once

#include <SFML/Graphics.hpp>

// Fenêtre modale affichée au lancement (et rouvrable avec H)
// pour présenter l'histoire, les règles et les raccourcis du jeu.
class PopUpAccueil {
    bool ouverte_ = true;
    bool premierLancement_ = true;
    bool etaitEnCoursAvantAide_ = false;
    sf::FloatRect zoneCarte_;
    sf::FloatRect boutonFermer_;

public:
    bool estOuverte() const;
    void ouvrir(bool& enCours);
    void fermer(bool& enCours);

    void traiterEvenement(const sf::Event& evenement, bool& enCours);
    void afficher(sf::RenderWindow& fenetre, const sf::Font& police,
                  sf::Vector2f positionSouris);
};
