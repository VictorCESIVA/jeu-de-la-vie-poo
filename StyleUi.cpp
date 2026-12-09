#include "StyleUi.h"

#include <cmath>

namespace StyleUi {

const float LARGEUR_PANNEAU = 290.0f;
const float MARGE_GRILLE = 24.0f;
const float MARGE_PANNEAU = 16.0f;

namespace Couleurs {
const sf::Color FOND_CANVAS(15, 23, 42);
const sf::Color FOND_GRILLE(19, 28, 46);
const sf::Color BORDURE_GRILLE(51, 65, 85);
const sf::Color BORDURE_TORE(56, 189, 248);

const sf::Color CELLULE_MORTE(24, 34, 56);
const sf::Color CELLULE_VIVANTE(52, 211, 153);
const sf::Color OBSTACLE_VIVANT(59, 130, 246);
const sf::Color OBSTACLE_MORT(100, 116, 139);

const sf::Color FOND_PANNEAU(22, 31, 48);
const sf::Color SEPARATEUR(51, 65, 85);
const sf::Color CARTE_FOND(15, 23, 42);
const sf::Color CARTE_BORDURE(45, 58, 79);

const sf::Color BOUTON_FOND(30, 41, 59);
const sf::Color BOUTON_SURVOL(43, 57, 82);
const sf::Color BOUTON_BORDURE(64, 79, 102);
const sf::Color BOUTON_DESACTIVE(22, 30, 46);

const sf::Color ACTIF_FOND(21, 94, 117);
const sf::Color ACTIF_BORDURE(56, 189, 248);

const sf::Color LECTURE_FOND(16, 110, 78);
const sf::Color LECTURE_HOVER(22, 141, 100);
const sf::Color LECTURE_BORDURE(52, 211, 153);
const sf::Color PAUSE_FOND(133, 77, 14);
const sf::Color PAUSE_BORDURE(251, 191, 36);
const sf::Color VIOLET_FOND(67, 56, 202);
const sf::Color VIOLET_BORDURE(129, 140, 248);

const sf::Color TEXTE_PRINCIPAL(241, 245, 249);
const sf::Color TEXTE_SECONDAIRE(148, 163, 184);
const sf::Color TEXTE_ATTENUE(90, 104, 126);
const sf::Color INFO_SUCCES(52, 211, 153);
const sf::Color INFO_ERREUR(248, 113, 113);
const sf::Color STATUT_STABLE(56, 189, 248);
const sf::Color STATUT_PAUSE(251, 191, 36);
}  // namespace Couleurs

sf::String texteUtf8(const std::string& texte) {
    return sf::String::fromUtf8(texte.begin(), texte.end());
}

void centrerTexte(sf::Text& texte, const sf::FloatRect& zone) {
    const sf::FloatRect limites = texte.getLocalBounds();
    texte.setPosition(
        std::round(zone.left + (zone.width - limites.width) / 2.0f - limites.left),
        std::round(zone.top + (zone.height - limites.height) / 2.0f - limites.top));
}

void dessinerBoite(sf::RenderWindow& fenetre, float x, float y,
                   float largeur, float hauteur,
                   sf::Color fond, sf::Color bordure, float epaisseur) {
    sf::RectangleShape boite(sf::Vector2f(largeur, hauteur));
    boite.setPosition(x, y);
    boite.setFillColor(fond);
    boite.setOutlineThickness(epaisseur);
    boite.setOutlineColor(bordure);
    fenetre.draw(boite);
}

}  // namespace StyleUi
