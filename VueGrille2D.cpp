#include "VueGrille2D.h"

#include "StyleUi.h"

#include <algorithm>
#include <cmath>
#include <cstddef>

void VueGrille2D::calculerGeometrie(const Grille& grille, float hauteurMin) {
    const float tailleBrute = std::min(
        840.0f / static_cast<float>(grille.colonnes()),
        720.0f / static_cast<float>(grille.lignes()));
    tailleCellule_ = std::max(3.0f, std::min(44.0f, tailleBrute));
    if (tailleCellule_ >= 4.0f) {
        tailleCellule_ = std::floor(tailleCellule_);
    }

    const float largeurGrille = static_cast<float>(grille.colonnes()) * tailleCellule_;
    const float hauteurGrille = static_cast<float>(grille.lignes()) * tailleCellule_;

    largeurZone_ = std::max(660.0f, largeurGrille + 2.0f * StyleUi::MARGE_GRILLE);
    const float plancher = std::max(640.0f, hauteurMin);
    hauteurZone_ = std::max(plancher, hauteurGrille + 2.0f * StyleUi::MARGE_GRILLE);

    origineX_ = std::floor((largeurZone_ - largeurGrille) / 2.0f);
    origineY_ = std::floor((hauteurZone_ - hauteurGrille) / 2.0f);
    reconstruire(grille);
}

void VueGrille2D::reconstruire(const Grille& grille) {
    const std::size_t total = static_cast<std::size_t>(grille.lignes()) *
                              static_cast<std::size_t>(grille.colonnes()) * 4;
    cellules_.resize(total);

    const float ecart = (afficherQuadrillage_ && tailleCellule_ >= 6.0f) ? 1.0f : 0.0f;
    const float cote = std::max(1.0f, tailleCellule_ - ecart);

    std::size_t sommet = 0;
    for (int l = 0; l < grille.lignes(); ++l) {
        for (int c = 0; c < grille.colonnes(); ++c) {
            const float x = origineX_ + static_cast<float>(c) * tailleCellule_;
            const float y = origineY_ + static_cast<float>(l) * tailleCellule_;
            cellules_[sommet].position = sf::Vector2f(x, y);
            cellules_[sommet + 1].position = sf::Vector2f(x + cote, y);
            cellules_[sommet + 2].position = sf::Vector2f(x + cote, y + cote);
            cellules_[sommet + 3].position = sf::Vector2f(x, y + cote);
            sommet += 4;
        }
    }
}

void VueGrille2D::basculerQuadrillage(const Grille& grille) {
    afficherQuadrillage_ = !afficherQuadrillage_;
    reconstruire(grille);
}

float VueGrille2D::largeurZone() const {
    return largeurZone_;
}

float VueGrille2D::hauteurZone() const {
    return hauteurZone_;
}

bool VueGrille2D::afficherQuadrillage() const {
    return afficherQuadrillage_;
}

bool VueGrille2D::celluleSousSouris(const Grille& grille, sf::Vector2f position,
                                    int& ligne, int& colonne) const {
    const float dx = position.x - origineX_;
    const float dy = position.y - origineY_;
    if (tailleCellule_ <= 0.0f || dx < 0.0f || dy < 0.0f) {
        return false;
    }

    const int col = static_cast<int>(dx / tailleCellule_);
    const int lig = static_cast<int>(dy / tailleCellule_);
    if (lig < 0 || lig >= grille.lignes() || col < 0 || col >= grille.colonnes()) {
        return false;
    }

    ligne = lig;
    colonne = col;
    return true;
}

void VueGrille2D::afficher(sf::RenderWindow& fenetre, const Grille& grille) {
    using namespace StyleUi;
    const float largeurGrille = static_cast<float>(grille.colonnes()) * tailleCellule_;
    const float hauteurGrille = static_cast<float>(grille.lignes()) * tailleCellule_;

    dessinerBoite(fenetre, origineX_ - 2.0f, origineY_ - 2.0f,
                  largeurGrille + 4.0f, hauteurGrille + 4.0f,
                  Couleurs::FOND_GRILLE,
                  grille.estTorique() ? Couleurs::BORDURE_TORE : Couleurs::BORDURE_GRILLE,
                  2.0f);

    std::size_t sommet = 0;
    for (int l = 0; l < grille.lignes(); ++l) {
        for (int c = 0; c < grille.colonnes(); ++c) {
            const bool vivante = grille.estVivante(l, c);
            sf::Color couleur = vivante ? Couleurs::CELLULE_VIVANTE : Couleurs::CELLULE_MORTE;
            if (grille.estObstacle(l, c)) {
                couleur = vivante ? Couleurs::OBSTACLE_VIVANT : Couleurs::OBSTACLE_MORT;
            }
            cellules_[sommet].color = couleur;
            cellules_[sommet + 1].color = couleur;
            cellules_[sommet + 2].color = couleur;
            cellules_[sommet + 3].color = couleur;
            sommet += 4;
        }
    }
    fenetre.draw(cellules_);
}

void VueGrille2D::afficherApercuSurvol(sf::RenderWindow& fenetre, const Grille& grille,
                                       sf::Vector2f positionSouris, bool outilObstacle,
                                       const Motif* motifSelectionne) const {
    using namespace StyleUi;
    int ligne = 0;
    int colonne = 0;
    if (!celluleSousSouris(grille, positionSouris, ligne, colonne)) {
        return;
    }

    const float ecart = (afficherQuadrillage_ && tailleCellule_ >= 6.0f) ? 1.0f : 0.0f;
    const float cote = std::max(1.0f, tailleCellule_ - ecart);

    if (motifSelectionne == nullptr) {
        sf::RectangleShape curseur(sf::Vector2f(cote, cote));
        curseur.setPosition(origineX_ + static_cast<float>(colonne) * tailleCellule_,
                            origineY_ + static_cast<float>(ligne) * tailleCellule_);
        curseur.setFillColor(sf::Color(255, 255, 255, 35));
        curseur.setOutlineThickness(1.0f);
        curseur.setOutlineColor(outilObstacle ? Couleurs::OBSTACLE_VIVANT
                                              : Couleurs::CELLULE_VIVANTE);
        fenetre.draw(curseur);
        return;
    }

    const int ligDepart = ligne - motifSelectionne->lignes() / 2;
    const int colDepart = colonne - motifSelectionne->colonnes() / 2;
    const bool valide = ligDepart >= 0 && colDepart >= 0 &&
                        ligDepart + motifSelectionne->lignes() <= grille.lignes() &&
                        colDepart + motifSelectionne->colonnes() <= grille.colonnes();
    const sf::Color teinte = valide ? sf::Color(52, 211, 153, 125)
                                    : sf::Color(248, 113, 113, 125);

    sf::RectangleShape caseFantome(sf::Vector2f(cote, cote));
    caseFantome.setFillColor(teinte);

    for (int ml = 0; ml < motifSelectionne->lignes(); ++ml) {
        for (int mc = 0; mc < motifSelectionne->colonnes(); ++mc) {
            if (!motifSelectionne->estVivante(ml, mc)) {
                continue;
            }
            const int gl = ligDepart + ml;
            const int gc = colDepart + mc;
            if (gl < 0 || gl >= grille.lignes() || gc < 0 || gc >= grille.colonnes()) {
                continue;
            }
            caseFantome.setPosition(origineX_ + static_cast<float>(gc) * tailleCellule_,
                                    origineY_ + static_cast<float>(gl) * tailleCellule_);
            fenetre.draw(caseFantome);
        }
    }
}
