#pragma once

#include <SFML/Graphics.hpp>

#include <string>

// Palette de couleurs et fonctions utilitaires partagées entre les vues SFML.
namespace StyleUi {

extern const float LARGEUR_PANNEAU;
extern const float MARGE_GRILLE;
extern const float MARGE_PANNEAU;

namespace Couleurs {
extern const sf::Color FOND_CANVAS;
extern const sf::Color FOND_GRILLE;
extern const sf::Color BORDURE_GRILLE;
extern const sf::Color BORDURE_TORE;

extern const sf::Color CELLULE_MORTE;
extern const sf::Color CELLULE_VIVANTE;
extern const sf::Color OBSTACLE_VIVANT;
extern const sf::Color OBSTACLE_MORT;

extern const sf::Color FOND_PANNEAU;
extern const sf::Color SEPARATEUR;
extern const sf::Color CARTE_FOND;
extern const sf::Color CARTE_BORDURE;

extern const sf::Color BOUTON_FOND;
extern const sf::Color BOUTON_SURVOL;
extern const sf::Color BOUTON_BORDURE;
extern const sf::Color BOUTON_DESACTIVE;

extern const sf::Color ACTIF_FOND;
extern const sf::Color ACTIF_BORDURE;

extern const sf::Color LECTURE_FOND;
extern const sf::Color LECTURE_HOVER;
extern const sf::Color LECTURE_BORDURE;
extern const sf::Color PAUSE_FOND;
extern const sf::Color PAUSE_BORDURE;
extern const sf::Color VIOLET_FOND;
extern const sf::Color VIOLET_BORDURE;

extern const sf::Color TEXTE_PRINCIPAL;
extern const sf::Color TEXTE_SECONDAIRE;
extern const sf::Color TEXTE_ATTENUE;
extern const sf::Color INFO_SUCCES;
extern const sf::Color INFO_ERREUR;
extern const sf::Color STATUT_STABLE;
extern const sf::Color STATUT_PAUSE;
}  // namespace Couleurs

sf::String texteUtf8(const std::string& texte);
void centrerTexte(sf::Text& texte, const sf::FloatRect& zone);
void dessinerBoite(sf::RenderWindow& fenetre, float x, float y,
                   float largeur, float hauteur,
                   sf::Color fond, sf::Color bordure, float epaisseur = 1.0f);

}  // namespace StyleUi
