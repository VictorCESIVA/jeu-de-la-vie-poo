#include "PanneauControle.h"

#include "StyleUi.h"

#include <cstddef>
#include <string>

namespace {
const float HAUTEUR_BOUTON = 28.0f;
const float ESPACE_LIGNE = 6.0f;
const float ESPACE_COL = 8.0f;
}  // namespace

bool PanneauControle::estCommandeUniquement2D(Commande commande) {
    return commande == Commande::Sauvegarder || commande == Commande::Regle ||
           commande == Commande::Cellule || commande == Commande::Obstacle ||
           commande == Commande::Motif || commande == Commande::Quadrillage;
}

void PanneauControle::ajouterSection(const sf::Font& police, const std::string& titre,
                                     float x, float& y) {
    sf::Text texte(StyleUi::texteUtf8(titre), police, 11);
    texte.setStyle(sf::Text::Bold);
    texte.setFillColor(StyleUi::Couleurs::TEXTE_SECONDAIRE);
    texte.setPosition(x, y);
    etiquettes_.push_back(texte);
    y += 17.0f;
}

void PanneauControle::ajouterBouton(const sf::Font& police, const std::string& libelle,
                                    Commande commande, int indiceMotif,
                                    float x, float y, float largeur) {
    Bouton bouton;
    bouton.forme.setSize(sf::Vector2f(largeur, HAUTEUR_BOUTON));
    bouton.forme.setPosition(x, y);
    bouton.forme.setOutlineThickness(1.0f);

    bouton.texte.setFont(police);
    bouton.texte.setString(StyleUi::texteUtf8(libelle));
    bouton.texte.setCharacterSize(12);
    bouton.texte.setFillColor(StyleUi::Couleurs::TEXTE_PRINCIPAL);
    StyleUi::centrerTexte(bouton.texte, bouton.forme.getGlobalBounds());

    bouton.commande = commande;
    bouton.indiceMotif = indiceMotif;
    boutons_.push_back(bouton);
}

void PanneauControle::construire(const sf::Font& police, const std::vector<Motif>& motifs) {
    boutons_.clear();
    etiquettes_.clear();

    const float largeurUtile = StyleUi::LARGEUR_PANNEAU - 2.0f * StyleUi::MARGE_PANNEAU;
    const float demi = (largeurUtile - ESPACE_COL) / 2.0f;
    const float col1 = 0.0f;
    const float col2 = demi + ESPACE_COL;

    float y = 46.0f;
    carteStatsY_ = y;
    y += 80.0f;

    ajouterBouton(police, "Vue 3D (V)", Commande::Mode3D, -1, col1, y, demi);
    ajouterBouton(police, "Règles (H)", Commande::Aide, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + 10.0f;

    ajouterSection(police, "SIMULATION", col1, y);
    ajouterBouton(police, "Lecture", Commande::LecturePause, -1, col1, y, demi);
    ajouterBouton(police, "Pas (N)", Commande::Pas, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + ESPACE_LIGNE;
    ajouterBouton(police, "- Lent (-)", Commande::VitesseMoins, -1, col1, y, demi);
    ajouterBouton(police, "+ Rapide (+)", Commande::VitessePlus, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + 10.0f;

    ajouterSection(police, "GRILLE", col1, y);
    ajouterBouton(police, "Reset (R)", Commande::Reinitialiser, -1, col1, y, demi);
    ajouterBouton(police, "Effacer (C)", Commande::Effacer, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + ESPACE_LIGNE;
    ajouterBouton(police, "Aléatoire (A)", Commande::Aleatoire, -1, col1, y, demi);
    ajouterBouton(police, "Sauver (S)", Commande::Sauvegarder, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + ESPACE_LIGNE;
    ajouterBouton(police, "Tore : Non (T)", Commande::Tore, -1, col1, y, demi);
    ajouterBouton(police, "Conway (B)", Commande::Regle, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + 10.0f;

    ajouterSection(police, "OUTILS", col1, y);
    ajouterBouton(police, "Cellule (0)", Commande::Cellule, -1, col1, y, demi);
    ajouterBouton(police, "Obstacle (O)", Commande::Obstacle, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + 10.0f;

    ajouterSection(police, "MOTIFS", col1, y);
    for (int i = 0; i < static_cast<int>(motifs.size()); ++i) {
        const std::string libelle =
            motifs[static_cast<std::size_t>(i)].nom() + " (" + std::to_string(i + 1) + ")";
        const float bx = (i % 2 == 0) ? col1 : col2;
        ajouterBouton(police, libelle, Commande::Motif, i, bx, y, demi);
        if (i % 2 == 1 || i == static_cast<int>(motifs.size()) - 1) {
            y += HAUTEUR_BOUTON + ESPACE_LIGNE;
        }
    }
    ajouterBouton(police, "Pivoter (E)", Commande::Pivoter, -1, col1, y, demi);
    ajouterBouton(police, "Grille : Oui (G)", Commande::Quadrillage, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + 10.0f;

    ajouterSection(police, "LÉGENDE", col1, y);
    legendeY_ = y;
    y += 42.0f;

    messageY_ = y;
    hauteurMin_ = messageY_ + 40.0f;
}

float PanneauControle::hauteurMin() const {
    return hauteurMin_;
}

bool PanneauControle::detecterClic(sf::Vector2f position, float panneauX,
                                   Commande& commande, int& indiceMotif) const {
    const sf::Vector2f locale(position.x - (panneauX + StyleUi::MARGE_PANNEAU), position.y);
    for (const Bouton& bouton : boutons_) {
        if (bouton.forme.getGlobalBounds().contains(locale)) {
            commande = bouton.commande;
            indiceMotif = bouton.indiceMotif;
            return true;
        }
    }
    return false;
}

void PanneauControle::afficherCarteStats(sf::RenderWindow& fenetre, const sf::Font& police,
                                         float x, float largeur,
                                         const EtatAffichage& etat) const {
    using namespace StyleUi;
    dessinerBoite(fenetre, x, carteStatsY_, largeur, 70.0f,
                  Couleurs::CARTE_FOND, Couleurs::CARTE_BORDURE);

    const std::pair<std::string, std::string> stats[4] = {
        {"Itération", std::to_string(etat.iteration)},
        {"Vivantes", std::to_string(etat.vivantes)},
        {"Délai", std::to_string(etat.delaiMs) + " ms"},
        {etat.libelleDim, etat.valeurDim}};

    const float demi = largeur / 2.0f;
    for (int i = 0; i < 4; ++i) {
        const float sx = x + (i % 2 == 0 ? 12.0f : demi + 8.0f);
        const float sy = carteStatsY_ + (i < 2 ? 6.0f : 38.0f);

        sf::Text titre(texteUtf8(stats[i].first), police, 10);
        titre.setFillColor(Couleurs::TEXTE_SECONDAIRE);
        titre.setPosition(sx, sy);
        fenetre.draw(titre);

        sf::Text val(texteUtf8(stats[i].second), police, 13);
        val.setStyle(sf::Text::Bold);
        val.setFillColor(Couleurs::TEXTE_PRINCIPAL);
        val.setPosition(sx, sy + 12.0f);
        fenetre.draw(val);
    }
}

void PanneauControle::afficherLegende(sf::RenderWindow& fenetre, const sf::Font& police,
                                      float x, float largeur) const {
    using namespace StyleUi;
    const std::pair<std::string, sf::Color> items[4] = {
        {"Vivante", Couleurs::CELLULE_VIVANTE},
        {"Morte", Couleurs::CELLULE_MORTE},
        {"Obst. vivant", Couleurs::OBSTACLE_VIVANT},
        {"Obst. mort", Couleurs::OBSTACLE_MORT}};

    const float demi = largeur / 2.0f;
    for (int i = 0; i < 4; ++i) {
        const float ix = x + (i % 2 == 0 ? 0.0f : demi);
        const float iy = legendeY_ + (i < 2 ? 0.0f : 19.0f);

        dessinerBoite(fenetre, ix, iy + 2.0f, 11.0f, 11.0f,
                      items[i].second, Couleurs::BORDURE_GRILLE);

        sf::Text label(texteUtf8(items[i].first), police, 11);
        label.setFillColor(Couleurs::TEXTE_SECONDAIRE);
        label.setPosition(ix + 17.0f, iy + 1.0f);
        fenetre.draw(label);
    }
}

void PanneauControle::afficherMessage(sf::RenderWindow& fenetre, const sf::Font& police,
                                      float x, float largeur,
                                      const EtatAffichage& etat) const {
    using namespace StyleUi;
    const bool vide = etat.message.empty();
    const sf::Color bordure = vide ? Couleurs::CARTE_BORDURE
                                   : (etat.messageErreur ? Couleurs::INFO_ERREUR
                                                         : Couleurs::INFO_SUCCES);
    dessinerBoite(fenetre, x, messageY_, largeur, 28.0f, Couleurs::CARTE_FOND, bordure);

    const std::string texteDefaut = etat.mode3D ? "Glisser : tourner · Molette : zoom"
                                                : "Clic droit : gomme / pivoter";
    sf::Text texte(texteUtf8(vide ? texteDefaut : etat.message), police, 11);
    texte.setFillColor(vide ? Couleurs::TEXTE_SECONDAIRE
                            : (etat.messageErreur ? Couleurs::INFO_ERREUR
                                                  : Couleurs::INFO_SUCCES));
    centrerTexte(texte, sf::FloatRect(x, messageY_, largeur, 28.0f));
    fenetre.draw(texte);
}

void PanneauControle::afficher(sf::RenderWindow& fenetre, const sf::Font& police,
                               float panneauX, float hauteurFenetre,
                               sf::Vector2f positionSouris,
                               const EtatAffichage& etat) const {
    using namespace StyleUi;
    const float x = panneauX + MARGE_PANNEAU;
    const float largeurUtile = LARGEUR_PANNEAU - 2.0f * MARGE_PANNEAU;

    sf::RectangleShape fond(sf::Vector2f(LARGEUR_PANNEAU, hauteurFenetre));
    fond.setPosition(panneauX, 0.0f);
    fond.setFillColor(Couleurs::FOND_PANNEAU);
    fenetre.draw(fond);

    sf::RectangleShape separateur(sf::Vector2f(1.0f, hauteurFenetre));
    separateur.setPosition(panneauX, 0.0f);
    separateur.setFillColor(Couleurs::SEPARATEUR);
    fenetre.draw(separateur);

    // En-tête : titre + pastille d'état
    sf::Text titre(texteUtf8("JEU DE LA VIE"), police, 16);
    titre.setStyle(sf::Text::Bold);
    titre.setFillColor(Couleurs::TEXTE_PRINCIPAL);
    titre.setPosition(x, 15.0f);
    fenetre.draw(titre);

    std::string libelleEtat = "En pause";
    sf::Color couleurEtat = Couleurs::STATUT_PAUSE;
    if (etat.stable) {
        libelleEtat = "Stable";
        couleurEtat = Couleurs::STATUT_STABLE;
    } else if (!etat.mode3D && etat.limiteAtteinte) {
        libelleEtat = "Limite";
        couleurEtat = Couleurs::INFO_ERREUR;
    } else if (etat.enCours) {
        libelleEtat = "En cours";
        couleurEtat = Couleurs::CELLULE_VIVANTE;
    }

    const sf::FloatRect zonePastille(x + largeurUtile - 92.0f, 13.0f, 92.0f, 22.0f);
    dessinerBoite(fenetre, zonePastille.left, zonePastille.top,
                  zonePastille.width, zonePastille.height,
                  Couleurs::CARTE_FOND, couleurEtat);
    sf::Text texteEtat(texteUtf8(libelleEtat), police, 11);
    texteEtat.setStyle(sf::Text::Bold);
    texteEtat.setFillColor(couleurEtat);
    centrerTexte(texteEtat, zonePastille);
    fenetre.draw(texteEtat);

    afficherCarteStats(fenetre, police, x, largeurUtile, etat);

    for (sf::Text copie : etiquettes_) {
        copie.move(x, 0.0f);
        fenetre.draw(copie);
    }

    const sf::Vector2f sourisLocale(positionSouris.x - x, positionSouris.y);
    for (const Bouton& bouton : boutons_) {
        bool actif = false;
        const bool desactive = etat.mode3D && estCommandeUniquement2D(bouton.commande);
        sf::Color fondBtn = desactive ? Couleurs::BOUTON_DESACTIVE : Couleurs::BOUTON_FOND;
        sf::Color bordureBtn = desactive ? Couleurs::CARTE_BORDURE : Couleurs::BOUTON_BORDURE;
        sf::Color couleurTexte = desactive ? Couleurs::TEXTE_ATTENUE : Couleurs::TEXTE_PRINCIPAL;
        std::string libelle;

        switch (bouton.commande) {
        case Commande::Mode3D:
            libelle = etat.mode3D ? "Vue 2D (V)" : "Vue 3D (V)";
            if (etat.mode3D) {
                fondBtn = Couleurs::VIOLET_FOND;
                bordureBtn = Couleurs::VIOLET_BORDURE;
                actif = true;
            }
            break;
        case Commande::LecturePause:
            libelle = etat.enCours ? "Pause" : "Lecture";
            fondBtn = etat.enCours ? Couleurs::PAUSE_FOND : Couleurs::LECTURE_FOND;
            bordureBtn = etat.enCours ? Couleurs::PAUSE_BORDURE : Couleurs::LECTURE_BORDURE;
            actif = true;
            break;
        case Commande::Tore:
            libelle = etat.torique ? "Tore : Oui (T)" : "Tore : Non (T)";
            actif = etat.torique;
            break;
        case Commande::Regle:
            libelle = etat.mode3D ? "Life 4555"
                                  : (etat.regleHighLife ? "HighLife (B)" : "Conway (B)");
            if (!etat.mode3D && etat.regleHighLife) {
                fondBtn = Couleurs::VIOLET_FOND;
                bordureBtn = Couleurs::VIOLET_BORDURE;
                actif = true;
            }
            break;
        case Commande::Pivoter:
            libelle = etat.mode3D ? (etat.rotationAuto ? "Rot. auto : Oui" : "Rot. auto : Non")
                                  : "Pivoter (E)";
            actif = etat.mode3D && etat.rotationAuto;
            break;
        case Commande::Quadrillage:
            libelle = etat.quadrillage ? "Grille : Oui (G)" : "Grille : Non (G)";
            break;
        case Commande::Cellule:
            actif = !etat.mode3D && etat.motifSelectionne < 0 && !etat.outilObstacle;
            break;
        case Commande::Obstacle:
            actif = !etat.mode3D && etat.outilObstacle;
            break;
        case Commande::Motif:
            actif = !etat.mode3D && bouton.indiceMotif == etat.motifSelectionne;
            break;
        default:
            break;
        }

        if (actif && fondBtn == Couleurs::BOUTON_FOND) {
            fondBtn = Couleurs::ACTIF_FOND;
            bordureBtn = Couleurs::ACTIF_BORDURE;
        } else if (!actif && !desactive && !etat.accueilOuvert &&
                   bouton.forme.getGlobalBounds().contains(sourisLocale)) {
            fondBtn = Couleurs::BOUTON_SURVOL;
        }

        sf::RectangleShape forme = bouton.forme;
        forme.move(x, 0.0f);
        forme.setFillColor(fondBtn);
        forme.setOutlineColor(bordureBtn);
        fenetre.draw(forme);

        sf::Text texte = bouton.texte;
        texte.setFillColor(couleurTexte);
        if (!libelle.empty()) {
            texte.setString(texteUtf8(libelle));
            centrerTexte(texte, bouton.forme.getGlobalBounds());
        }
        texte.move(x, 0.0f);
        fenetre.draw(texte);
    }

    afficherLegende(fenetre, police, x, largeurUtile);
    afficherMessage(fenetre, police, x, largeurUtile, etat);
}
