#include "ModeGraphique.h"

#include "FichierGrille.h"
#include "Regle.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

const float LARGEUR_PANNEAU = 290.0f;
const float MARGE_GRILLE = 24.0f;
const float MARGE_PANNEAU = 16.0f;
const float HAUTEUR_BOUTON = 28.0f;
const float ESPACE_LIGNE = 6.0f;
const float ESPACE_COL = 8.0f;
const std::string FICHIER_SAUVEGARDE = "sauvegarde.txt";
const Regle3D REGLE_3D;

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

void dessinerBoite(sf::RenderWindow& fenetre, float x, float y, float largeur, float hauteur,
                   sf::Color fond, sf::Color bordure, float epaisseur = 1.0f) {
    sf::RectangleShape boite(sf::Vector2f(largeur, hauteur));
    boite.setPosition(x, y);
    boite.setFillColor(fond);
    boite.setOutlineThickness(epaisseur);
    boite.setOutlineColor(bordure);
    fenetre.draw(boite);
}

}  // namespace

bool ModeGraphique::estCommandeUniquement2D(Commande commande) {
    return commande == Commande::Sauvegarder || commande == Commande::Regle ||
           commande == Commande::Cellule || commande == Commande::Obstacle ||
           commande == Commande::Motif || commande == Commande::Quadrillage;
}

ModeGraphique::ModeGraphique(int delaiMs)
    : delaiMs_(delaiMs), motifs_(Motif::predefinis()) {
    if (delaiMs_ < 10) {
        throw std::invalid_argument("Le délai graphique doit être d'au moins 10 ms.");
    }
    chargerPolice();
}

void ModeGraphique::chargerPolice() {
    const char* chemins[] = {
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf"
    };

    for (const char* chemin : chemins) {
        if (police_.loadFromFile(chemin)) {
            return;
        }
    }

    throw std::runtime_error(
        "Impossible de charger une police système (DejaVuSans / LiberationSans / Arial).");
}

void ModeGraphique::calculerGeometrie(const Grille& grille) {
    const float tailleBrute = std::min(
        840.0f / static_cast<float>(grille.colonnes()),
        720.0f / static_cast<float>(grille.lignes()));
    tailleCellule_ = std::max(3.0f, std::min(44.0f, tailleBrute));
    if (tailleCellule_ >= 4.0f) {
        tailleCellule_ = std::floor(tailleCellule_);
    }

    const float largeurGrille = static_cast<float>(grille.colonnes()) * tailleCellule_;
    const float hauteurGrille = static_cast<float>(grille.lignes()) * tailleCellule_;

    construireInterface();

    largeurZoneGrille_ = std::max(660.0f, largeurGrille + 2.0f * MARGE_GRILLE);
    const float hauteurMinFenetre = std::max(640.0f, hauteurInterface_);
    const float hauteurTotale = std::max(hauteurMinFenetre, hauteurGrille + 2.0f * MARGE_GRILLE);

    origineGrilleX_ = std::floor((largeurZoneGrille_ - largeurGrille) / 2.0f);
    origineGrilleY_ = std::floor((hauteurTotale - hauteurGrille) / 2.0f);
    hauteurInterface_ = hauteurTotale;
}

void ModeGraphique::construireGrilleGraphique(const Grille& grille) {
    const std::size_t total = static_cast<std::size_t>(grille.lignes()) *
                              static_cast<std::size_t>(grille.colonnes()) * 4;
    cellules_.resize(total);

    const float ecart = (afficherQuadrillage_ && tailleCellule_ >= 6.0f) ? 1.0f : 0.0f;
    const float cote = std::max(1.0f, tailleCellule_ - ecart);

    std::size_t sommet = 0;
    for (int l = 0; l < grille.lignes(); ++l) {
        for (int c = 0; c < grille.colonnes(); ++c) {
            const float x = origineGrilleX_ + static_cast<float>(c) * tailleCellule_;
            const float y = origineGrilleY_ + static_cast<float>(l) * tailleCellule_;
            cellules_[sommet].position = sf::Vector2f(x, y);
            cellules_[sommet + 1].position = sf::Vector2f(x + cote, y);
            cellules_[sommet + 2].position = sf::Vector2f(x + cote, y + cote);
            cellules_[sommet + 3].position = sf::Vector2f(x, y + cote);
            sommet += 4;
        }
    }
}

void ModeGraphique::ajouterEtiquetteSection(const std::string& titre, float x, float& y) {
    Etiquette et;
    et.texte.setFont(police_);
    et.texte.setString(texteUtf8(titre));
    et.texte.setCharacterSize(11);
    et.texte.setStyle(sf::Text::Bold);
    et.texte.setFillColor(Couleurs::TEXTE_SECONDAIRE);
    et.texte.setPosition(x, y);
    etiquettes_.push_back(et);
    y += 17.0f;
}

void ModeGraphique::ajouterBouton(const std::string& libelle, Commande commande,
                                  int indiceMotif, float x, float y, float largeur) {
    Bouton bouton;
    bouton.forme.setSize(sf::Vector2f(largeur, HAUTEUR_BOUTON));
    bouton.forme.setPosition(x, y);
    bouton.forme.setOutlineThickness(1.0f);

    bouton.texte.setFont(police_);
    bouton.texte.setString(texteUtf8(libelle));
    bouton.texte.setCharacterSize(12);
    bouton.texte.setFillColor(Couleurs::TEXTE_PRINCIPAL);
    centrerTexte(bouton.texte, bouton.forme.getGlobalBounds());

    bouton.commande = commande;
    bouton.indiceMotif = indiceMotif;
    boutons_.push_back(bouton);
}

void ModeGraphique::construireInterface() {
    boutons_.clear();
    etiquettes_.clear();

    const float largeurUtile = LARGEUR_PANNEAU - 2.0f * MARGE_PANNEAU;
    const float demi = (largeurUtile - ESPACE_COL) / 2.0f;
    const float col1 = 0.0f;
    const float col2 = demi + ESPACE_COL;

    float y = 14.0f;
    y += 32.0f;

    // Carte statistiques (2x2)
    carteStatsY_ = y;
    y += 70.0f + 10.0f;

    // Accès mode 3D et fenêtre Règles / Histoire
    ajouterBouton("Vue 3D (V)", Commande::Mode3D, -1, col1, y, demi);
    ajouterBouton("Règles (H)", Commande::Aide, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + 10.0f;

    // Section Simulation
    ajouterEtiquetteSection("SIMULATION", col1, y);
    ajouterBouton("Lecture", Commande::LecturePause, -1, col1, y, demi);
    ajouterBouton("Pas (N)", Commande::Pas, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + ESPACE_LIGNE;
    ajouterBouton("- Lent (-)", Commande::VitesseMoins, -1, col1, y, demi);
    ajouterBouton("+ Rapide (+)", Commande::VitessePlus, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + 10.0f;

    // Section Grille
    ajouterEtiquetteSection("GRILLE", col1, y);
    ajouterBouton("Reset (R)", Commande::Reinitialiser, -1, col1, y, demi);
    ajouterBouton("Effacer (C)", Commande::Effacer, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + ESPACE_LIGNE;
    ajouterBouton("Aléatoire (A)", Commande::Aleatoire, -1, col1, y, demi);
    ajouterBouton("Sauver (S)", Commande::Sauvegarder, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + ESPACE_LIGNE;
    ajouterBouton("Tore : Non (T)", Commande::Tore, -1, col1, y, demi);
    ajouterBouton("Conway (B)", Commande::Regle, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + 10.0f;

    // Section Outils
    ajouterEtiquetteSection("OUTILS", col1, y);
    ajouterBouton("Cellule (0)", Commande::Cellule, -1, col1, y, demi);
    ajouterBouton("Obstacle (O)", Commande::Obstacle, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + 10.0f;

    // Section Motifs
    ajouterEtiquetteSection("MOTIFS", col1, y);
    for (int i = 0; i < static_cast<int>(motifs_.size()); ++i) {
        const std::string libelle =
            motifs_[static_cast<std::size_t>(i)].nom() + " (" + std::to_string(i + 1) + ")";
        const float bx = (i % 2 == 0) ? col1 : col2;
        ajouterBouton(libelle, Commande::Motif, i, bx, y, demi);
        if (i % 2 == 1 || i == static_cast<int>(motifs_.size()) - 1) {
            y += HAUTEUR_BOUTON + ESPACE_LIGNE;
        }
    }
    ajouterBouton("Pivoter (E)", Commande::Pivoter, -1, col1, y, demi);
    ajouterBouton("Grille : Oui (G)", Commande::Quadrillage, -1, col2, y, demi);
    y += HAUTEUR_BOUTON + 10.0f;

    // Section Légende
    ajouterEtiquetteSection("LÉGENDE", col1, y);
    legendeY_ = y;
    y += 42.0f;

    // Bandeau message en bas
    messageY_ = y;
    hauteurInterface_ = messageY_ + 28.0f + 12.0f;
}

bool ModeGraphique::celluleSousSouris(const Grille& grille, sf::Vector2f position,
                                      int& ligne, int& colonne) const {
    const float dx = position.x - origineGrilleX_;
    const float dy = position.y - origineGrilleY_;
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

void ModeGraphique::definirMessage(const std::string& texte, bool erreur) {
    message_ = texte;
    messageErreur_ = erreur;
}

void ModeGraphique::prolongerBudgetSiLimite(const Jeu& jeu) {
    if (!limiteAtteinte_) {
        return;
    }
    limiteAtteinte_ = false;
    nombreIterationsMaximum_ = jeu.iteration() + budgetInitial_;
}

void ModeGraphique::ouvrirAccueil() {
    if (afficherAccueil_) {
        return;
    }
    etaitEnCoursAvantAide_ = enCours_;
    enCours_ = false;
    glisserActif_ = false;
    rotationCameraActive_ = false;
    afficherAccueil_ = true;
}

void ModeGraphique::fermerAccueil() {
    if (!afficherAccueil_) {
        return;
    }
    afficherAccueil_ = false;
    if (premierLancement_) {
        premierLancement_ = false;
        enCours_ = true;
    } else {
        enCours_ = etaitEnCoursAvantAide_;
    }
}

void ModeGraphique::basculerMode3D(const Jeu& jeu) {
    mode3D_ = !mode3D_;
    glisserActif_ = false;
    rotationCameraActive_ = false;
    if (mode3D_) {
        limiteAtteinte_ = false;
        definirMessage("Mode 3D : règle 4555 (B5/S45)");
    } else {
        if (jeu.iteration() >= nombreIterationsMaximum_) {
            limiteAtteinte_ = true;
            enCours_ = false;
        }
        definirMessage("Retour à la vue 2D");
    }
}

void ModeGraphique::basculerLecture(const Jeu& jeu) {
    if (mode3D_) {
        if (!grille3D_.estStable()) {
            enCours_ = !enCours_;
        }
        return;
    }
    if (!jeu.estStable() && !limiteAtteinte_) {
        enCours_ = !enCours_;
    }
}

void ModeGraphique::avancer(Jeu& jeu) {
    enCours_ = false;
    if (mode3D_) {
        grille3D_.iterer(REGLE_3D);
        return;
    }
    if (jeu.estStable() || jeu.iteration() >= nombreIterationsMaximum_) {
        return;
    }
    jeu.iterer();
    if (jeu.iteration() >= nombreIterationsMaximum_) {
        limiteAtteinte_ = true;
    }
}

void ModeGraphique::reinitialiser(Jeu& jeu) {
    enCours_ = false;
    glisserActif_ = false;
    if (mode3D_) {
        grille3D_.reinitialiser();
        definirMessage("Cube 3D réinitialisé");
        return;
    }
    jeu.reinitialiser();
    limiteAtteinte_ = false;
    nombreIterationsMaximum_ = budgetInitial_;
    definirMessage("");
}

void ModeGraphique::effacer(Jeu& jeu) {
    enCours_ = false;
    glisserActif_ = false;
    if (mode3D_) {
        grille3D_.effacer();
        definirMessage("Cube 3D effacé");
        return;
    }
    jeu.effacer();
    limiteAtteinte_ = false;
    nombreIterationsMaximum_ = budgetInitial_;
    definirMessage("");
}

void ModeGraphique::remplirAleatoire(Jeu& jeu) {
    enCours_ = false;
    glisserActif_ = false;
    if (mode3D_) {
        grille3D_.remplirAleatoire(0.20);
        definirMessage("Cube 3D généré aléatoirement");
        return;
    }
    jeu.remplirAleatoire(0.30);
    limiteAtteinte_ = false;
    nombreIterationsMaximum_ = budgetInitial_;
    definirMessage("Grille générée aléatoirement");
}

void ModeGraphique::sauvegarder(const Jeu& jeu) {
    if (mode3D_) {
        definirMessage("Sauvegarde disponible uniquement en 2D", true);
        return;
    }
    try {
        FichierGrille::ecrire(jeu.grille(), FICHIER_SAUVEGARDE);
        definirMessage("Sauvegardé : " + FICHIER_SAUVEGARDE);
    } catch (const std::exception& erreur) {
        definirMessage(erreur.what(), true);
    }
}

void ModeGraphique::changerDelai(int variation) {
    delaiMs_ = std::min(2000, std::max(10, delaiMs_ + variation));
}

void ModeGraphique::selectionnerCellule() {
    if (mode3D_) {
        definirMessage("Outil réservé à la vue 2D", true);
        return;
    }
    motifSelectionne_ = -1;
    outilObstacle_ = false;
    glisserActif_ = false;
    definirMessage("");
}

void ModeGraphique::selectionnerObstacle() {
    if (mode3D_) {
        definirMessage("Outil réservé à la vue 2D", true);
        return;
    }
    motifSelectionne_ = -1;
    outilObstacle_ = true;
    glisserActif_ = false;
    definirMessage("");
}

void ModeGraphique::selectionnerMotif(int indice) {
    if (mode3D_) {
        definirMessage("Motifs réservés à la vue 2D", true);
        return;
    }
    if (indice < 0 || indice >= static_cast<int>(motifs_.size())) {
        return;
    }
    motifSelectionne_ = indice;
    outilObstacle_ = false;
    glisserActif_ = false;
    definirMessage("");
}

void ModeGraphique::pivoterMotif() {
    if (mode3D_) {
        rendu3D_.basculerRotationAuto();
        definirMessage(rendu3D_.rotationAuto() ? "Rotation auto : activée"
                                               : "Rotation auto : coupée");
        return;
    }
    if (motifSelectionne_ < 0 || motifSelectionne_ >= static_cast<int>(motifs_.size())) {
        definirMessage("Sélectionnez un motif pour le pivoter", true);
        return;
    }
    motifs_[static_cast<std::size_t>(motifSelectionne_)] =
        motifs_[static_cast<std::size_t>(motifSelectionne_)].pivoter();
    definirMessage("Motif pivoté de 90°");
}

void ModeGraphique::basculerTorique(Jeu& jeu) {
    enCours_ = false;
    glisserActif_ = false;
    if (mode3D_) {
        grille3D_.definirTorique(!grille3D_.estTorique());
        definirMessage(grille3D_.estTorique() ? "Tore 3D : activé" : "Tore 3D : désactivé");
        return;
    }
    jeu.definirTorique(!jeu.grille().estTorique());
    definirMessage("");
    prolongerBudgetSiLimite(jeu);
}

void ModeGraphique::basculerRegle(Jeu& jeu) {
    if (mode3D_) {
        definirMessage("Règle 3D fixe : Life 4555 (B5/S45)", true);
        return;
    }
    static const RegleConway conway;
    static const RegleHighLife highLife;

    regleHighLife_ = !regleHighLife_;
    jeu.definirRegle(regleHighLife_ ? static_cast<const Regle&>(highLife)
                                    : static_cast<const Regle&>(conway));
    enCours_ = false;
    glisserActif_ = false;
    prolongerBudgetSiLimite(jeu);
    definirMessage(regleHighLife_ ? "Règle : HighLife (B36/S23)" : "Règle : Conway (B3/S23)");
}

void ModeGraphique::basculerQuadrillage(const Grille& grille) {
    if (mode3D_) {
        definirMessage("Quadrillage réservé à la vue 2D", true);
        return;
    }
    afficherQuadrillage_ = !afficherQuadrillage_;
    construireGrilleGraphique(grille);
}

void ModeGraphique::traiterEvenementAccueil(const sf::Event& evenement) {
    if (evenement.type == sf::Event::KeyPressed) {
        const sf::Keyboard::Key touche = evenement.key.code;
        if (touche == sf::Keyboard::Return || touche == sf::Keyboard::Escape ||
            touche == sf::Keyboard::Space || touche == sf::Keyboard::H) {
            fermerAccueil();
        }
    } else if (evenement.type == sf::Event::MouseButtonPressed &&
               evenement.mouseButton.button == sf::Mouse::Left) {
        const sf::Vector2f pos(static_cast<float>(evenement.mouseButton.x),
                               static_cast<float>(evenement.mouseButton.y));
        if (boutonFermerAccueil_.contains(pos) || !zoneCarteAccueil_.contains(pos)) {
            fermerAccueil();
        }
    }
}

void ModeGraphique::traiterTouche(sf::Keyboard::Key touche, Jeu& jeu) {
    switch (touche) {
    case sf::Keyboard::H:
        ouvrirAccueil();
        break;
    case sf::Keyboard::V:
        basculerMode3D(jeu);
        break;
    case sf::Keyboard::Space:
        basculerLecture(jeu);
        break;
    case sf::Keyboard::N:
    case sf::Keyboard::Right:
        avancer(jeu);
        break;
    case sf::Keyboard::Add:
    case sf::Keyboard::Equal:
        changerDelai(-50);
        break;
    case sf::Keyboard::Subtract:
    case sf::Keyboard::Hyphen:
        changerDelai(50);
        break;
    case sf::Keyboard::R:
        reinitialiser(jeu);
        break;
    case sf::Keyboard::C:
        effacer(jeu);
        break;
    case sf::Keyboard::A:
        remplirAleatoire(jeu);
        break;
    case sf::Keyboard::S:
        sauvegarder(jeu);
        break;
    case sf::Keyboard::T:
        basculerTorique(jeu);
        break;
    case sf::Keyboard::B:
        basculerRegle(jeu);
        break;
    case sf::Keyboard::E:
        pivoterMotif();
        break;
    case sf::Keyboard::G:
        basculerQuadrillage(jeu.grille());
        break;
    case sf::Keyboard::Num0:
    case sf::Keyboard::Numpad0:
        selectionnerCellule();
        break;
    case sf::Keyboard::O:
        selectionnerObstacle();
        break;
    case sf::Keyboard::Num1:
    case sf::Keyboard::Numpad1:
        selectionnerMotif(0);
        break;
    case sf::Keyboard::Num2:
    case sf::Keyboard::Numpad2:
        selectionnerMotif(1);
        break;
    case sf::Keyboard::Num3:
    case sf::Keyboard::Numpad3:
        selectionnerMotif(2);
        break;
    case sf::Keyboard::Num4:
    case sf::Keyboard::Numpad4:
        selectionnerMotif(3);
        break;
    case sf::Keyboard::Num5:
    case sf::Keyboard::Numpad5:
        selectionnerMotif(4);
        break;
    case sf::Keyboard::Num6:
    case sf::Keyboard::Numpad6:
        selectionnerMotif(5);
        break;
    default:
        break;
    }
}

bool ModeGraphique::traiterClicBouton(sf::Vector2f position, Jeu& jeu) {
    const sf::Vector2f locale(position.x - (largeurZoneGrille_ + MARGE_PANNEAU), position.y);
    for (const Bouton& bouton : boutons_) {
        if (!bouton.forme.getGlobalBounds().contains(locale)) {
            continue;
        }

        switch (bouton.commande) {
        case Commande::Mode3D:
            basculerMode3D(jeu);
            break;
        case Commande::Aide:
            ouvrirAccueil();
            break;
        case Commande::LecturePause:
            basculerLecture(jeu);
            break;
        case Commande::Pas:
            avancer(jeu);
            break;
        case Commande::VitesseMoins:
            changerDelai(50);
            break;
        case Commande::VitessePlus:
            changerDelai(-50);
            break;
        case Commande::Reinitialiser:
            reinitialiser(jeu);
            break;
        case Commande::Effacer:
            effacer(jeu);
            break;
        case Commande::Aleatoire:
            remplirAleatoire(jeu);
            break;
        case Commande::Sauvegarder:
            sauvegarder(jeu);
            break;
        case Commande::Tore:
            basculerTorique(jeu);
            break;
        case Commande::Regle:
            basculerRegle(jeu);
            break;
        case Commande::Cellule:
            selectionnerCellule();
            break;
        case Commande::Obstacle:
            selectionnerObstacle();
            break;
        case Commande::Motif:
            selectionnerMotif(bouton.indiceMotif);
            break;
        case Commande::Pivoter:
            pivoterMotif();
            break;
        case Commande::Quadrillage:
            basculerQuadrillage(jeu.grille());
            break;
        }
        return true;
    }
    return false;
}

void ModeGraphique::traiterClicGrille(sf::Vector2f position, sf::Mouse::Button bouton, Jeu& jeu) {
    int ligne = 0;
    int colonne = 0;
    if (!celluleSousSouris(jeu.grille(), position, ligne, colonne)) {
        return;
    }

    if (bouton == sf::Mouse::Right) {
        if (motifSelectionne_ >= 0) {
            pivoterMotif();
        } else if (!outilObstacle_) {
            jeu.modifierCellule(ligne, colonne, false);
            etatGlisser_ = false;
            boutonGlisser_ = sf::Mouse::Right;
            derniereLigneGlisser_ = ligne;
            derniereColonneGlisser_ = colonne;
            glisserActif_ = true;
            enCours_ = false;
            definirMessage("");
            prolongerBudgetSiLimite(jeu);
        }
        return;
    }

    bool modifie = false;
    if (outilObstacle_) {
        jeu.basculerObstacle(ligne, colonne);
        glisserActif_ = false;
        modifie = true;
    } else if (motifSelectionne_ < 0) {
        jeu.basculerCellule(ligne, colonne);
        etatGlisser_ = jeu.grille().estVivante(ligne, colonne);
        boutonGlisser_ = sf::Mouse::Left;
        derniereLigneGlisser_ = ligne;
        derniereColonneGlisser_ = colonne;
        glisserActif_ = true;
        modifie = true;
    } else {
        glisserActif_ = false;
        modifie = jeu.placerMotif(motifs_[static_cast<std::size_t>(motifSelectionne_)],
                                  ligne, colonne);
        if (!modifie) {
            definirMessage("Motif hors limites", true);
        }
    }

    if (modifie) {
        enCours_ = false;
        definirMessage("");
        prolongerBudgetSiLimite(jeu);
    }
}

void ModeGraphique::traiterGlisser(sf::Vector2f position, Jeu& jeu) {
    int ligne = 0;
    int colonne = 0;
    if (!celluleSousSouris(jeu.grille(), position, ligne, colonne)) {
        derniereLigneGlisser_ = -1;
        derniereColonneGlisser_ = -1;
        return;
    }

    if (ligne == derniereLigneGlisser_ && colonne == derniereColonneGlisser_) {
        return;
    }

    jeu.modifierCellule(ligne, colonne, etatGlisser_);
    derniereLigneGlisser_ = ligne;
    derniereColonneGlisser_ = colonne;
    enCours_ = false;
    definirMessage("");
    prolongerBudgetSiLimite(jeu);
}

void ModeGraphique::traiterEvenement(const sf::Event& evenement, sf::RenderWindow& fenetre,
                                     Jeu& jeu) {
    if (evenement.type == sf::Event::Closed) {
        fenetre.close();
        return;
    }

    if (evenement.type == sf::Event::MouseMoved) {
        positionSouris_ = sf::Vector2f(static_cast<float>(evenement.mouseMove.x),
                                       static_cast<float>(evenement.mouseMove.y));
    } else if (evenement.type == sf::Event::MouseLeft ||
               evenement.type == sf::Event::LostFocus) {
        glisserActif_ = false;
        rotationCameraActive_ = false;
        positionSouris_ = sf::Vector2f(-1.0f, -1.0f);
    }

    if (afficherAccueil_) {
        traiterEvenementAccueil(evenement);
        return;
    }

    if (evenement.type == sf::Event::KeyPressed) {
        traiterTouche(evenement.key.code, jeu);
    } else if (evenement.type == sf::Event::MouseWheelScrolled && mode3D_) {
        if (positionSouris_.x < largeurZoneGrille_) {
            rendu3D_.zoomer(evenement.mouseWheelScroll.delta);
        }
    } else if (evenement.type == sf::Event::MouseButtonPressed) {
        const sf::Vector2f pos(static_cast<float>(evenement.mouseButton.x),
                               static_cast<float>(evenement.mouseButton.y));
        positionSouris_ = pos;
        glisserActif_ = false;
        rotationCameraActive_ = false;
        if (evenement.mouseButton.button == sf::Mouse::Left) {
            if (!traiterClicBouton(pos, jeu)) {
                if (mode3D_ && pos.x < largeurZoneGrille_) {
                    rotationCameraActive_ = true;
                    dernierePosCamera_ = pos;
                } else {
                    traiterClicGrille(pos, sf::Mouse::Left, jeu);
                }
            }
        } else if (evenement.mouseButton.button == sf::Mouse::Right && !mode3D_) {
            traiterClicGrille(pos, sf::Mouse::Right, jeu);
        }
    } else if (evenement.type == sf::Event::MouseMoved) {
        if (mode3D_ && rotationCameraActive_) {
            if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
                const sf::Vector2f delta = positionSouris_ - dernierePosCamera_;
                rendu3D_.tourner(delta.x, delta.y);
                dernierePosCamera_ = positionSouris_;
            } else {
                rotationCameraActive_ = false;
            }
        } else if (!mode3D_ && glisserActif_) {
            if (sf::Mouse::isButtonPressed(boutonGlisser_)) {
                traiterGlisser(positionSouris_, jeu);
            } else {
                glisserActif_ = false;
            }
        }
    } else if (evenement.type == sf::Event::MouseButtonReleased) {
        if (evenement.mouseButton.button == sf::Mouse::Left) {
            rotationCameraActive_ = false;
        }
        if (evenement.mouseButton.button == boutonGlisser_) {
            glisserActif_ = false;
        }
    }
}

void ModeGraphique::afficherGrille(sf::RenderWindow& fenetre, const Jeu& jeu) {
    if (mode3D_) {
        const float w = largeurZoneGrille_ - 2.0f * MARGE_GRILLE;
        const float h = hauteurInterface_ - 2.0f * MARGE_GRILLE;
        dessinerBoite(fenetre, MARGE_GRILLE, MARGE_GRILLE, w, h,
                      Couleurs::FOND_GRILLE,
                      grille3D_.estTorique() ? Couleurs::BORDURE_TORE : Couleurs::BORDURE_GRILLE,
                      2.0f);
        rendu3D_.afficher(fenetre, grille3D_,
                          sf::FloatRect(MARGE_GRILLE, MARGE_GRILLE, w, h - 26.0f));

        sf::Text aide3D(
            texteUtf8("Glisser : tourner le cube  ·  Molette : zoomer  ·  E : rotation auto  ·  Règle 4555 (B5/S45)"),
            police_, 11);
        aide3D.setFillColor(Couleurs::TEXTE_SECONDAIRE);
        centrerTexte(aide3D, sf::FloatRect(MARGE_GRILLE, MARGE_GRILLE + h - 24.0f, w, 20.0f));
        fenetre.draw(aide3D);
        return;
    }

    const Grille& grille = jeu.grille();
    const float largeurGrille = static_cast<float>(grille.colonnes()) * tailleCellule_;
    const float hauteurGrille = static_cast<float>(grille.lignes()) * tailleCellule_;

    dessinerBoite(fenetre, origineGrilleX_ - 2.0f, origineGrilleY_ - 2.0f,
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
    if (!afficherAccueil_) {
        afficherApercuSurvol(fenetre, jeu);
    }
}

void ModeGraphique::afficherApercuSurvol(sf::RenderWindow& fenetre, const Jeu& jeu) const {
    int ligne = 0;
    int colonne = 0;
    if (!celluleSousSouris(jeu.grille(), positionSouris_, ligne, colonne)) {
        return;
    }

    const Grille& grille = jeu.grille();
    const float ecart = (afficherQuadrillage_ && tailleCellule_ >= 6.0f) ? 1.0f : 0.0f;
    const float cote = std::max(1.0f, tailleCellule_ - ecart);

    if (motifSelectionne_ < 0) {
        sf::RectangleShape curseur(sf::Vector2f(cote, cote));
        curseur.setPosition(origineGrilleX_ + static_cast<float>(colonne) * tailleCellule_,
                            origineGrilleY_ + static_cast<float>(ligne) * tailleCellule_);
        curseur.setFillColor(sf::Color(255, 255, 255, 35));
        curseur.setOutlineThickness(1.0f);
        curseur.setOutlineColor(outilObstacle_ ? Couleurs::OBSTACLE_VIVANT
                                               : Couleurs::CELLULE_VIVANTE);
        fenetre.draw(curseur);
        return;
    }

    const Motif& motif = motifs_[static_cast<std::size_t>(motifSelectionne_)];
    const int ligDepart = ligne - motif.lignes() / 2;
    const int colDepart = colonne - motif.colonnes() / 2;
    const bool valide = ligDepart >= 0 && colDepart >= 0 &&
                        ligDepart + motif.lignes() <= grille.lignes() &&
                        colDepart + motif.colonnes() <= grille.colonnes();
    const sf::Color teinte = valide ? sf::Color(52, 211, 153, 125)
                                    : sf::Color(248, 113, 113, 125);

    sf::RectangleShape caseFantome(sf::Vector2f(cote, cote));
    caseFantome.setFillColor(teinte);

    for (int ml = 0; ml < motif.lignes(); ++ml) {
        for (int mc = 0; mc < motif.colonnes(); ++mc) {
            if (!motif.estVivante(ml, mc)) {
                continue;
            }
            const int gl = ligDepart + ml;
            const int gc = colDepart + mc;
            if (gl < 0 || gl >= grille.lignes() || gc < 0 || gc >= grille.colonnes()) {
                continue;
            }
            caseFantome.setPosition(origineGrilleX_ + static_cast<float>(gc) * tailleCellule_,
                                    origineGrilleY_ + static_cast<float>(gl) * tailleCellule_);
            fenetre.draw(caseFantome);
        }
    }
}

void ModeGraphique::afficherCarteStats(sf::RenderWindow& fenetre, const Jeu& jeu,
                                       float x, float largeur) const {
    dessinerBoite(fenetre, x, carteStatsY_, largeur, 70.0f,
                  Couleurs::CARTE_FOND, Couleurs::CARTE_BORDURE);

    struct Stat {
        std::string libelle;
        std::string valeur;
    };
    const std::string iter = std::to_string(mode3D_ ? grille3D_.iteration() : jeu.iteration());
    const std::string vivantes = std::to_string(
        mode3D_ ? grille3D_.compterVivantes() : jeu.grille().compterVivantes());
    const std::string dimLabel = mode3D_ ? "Cube 3D" : "Grille";
    const std::string dimVal = mode3D_
        ? (std::to_string(grille3D_.taille()) + "x" + std::to_string(grille3D_.taille()) +
           "x" + std::to_string(grille3D_.taille()))
        : (std::to_string(jeu.grille().lignes()) + " x " + std::to_string(jeu.grille().colonnes()));

    const Stat stats[4] = {
        {"Itération", iter},
        {"Vivantes", vivantes},
        {"Délai", std::to_string(delaiMs_) + " ms"},
        {dimLabel, dimVal}};

    const float demi = largeur / 2.0f;
    for (int i = 0; i < 4; ++i) {
        const float sx = x + (i % 2 == 0 ? 12.0f : demi + 8.0f);
        const float sy = carteStatsY_ + (i < 2 ? 6.0f : 38.0f);

        sf::Text titre(texteUtf8(stats[i].libelle), police_, 10);
        titre.setFillColor(Couleurs::TEXTE_SECONDAIRE);
        titre.setPosition(sx, sy);
        fenetre.draw(titre);

        sf::Text val(texteUtf8(stats[i].valeur), police_, 13);
        val.setStyle(sf::Text::Bold);
        val.setFillColor(Couleurs::TEXTE_PRINCIPAL);
        val.setPosition(sx, sy + 12.0f);
        fenetre.draw(val);
    }
}

void ModeGraphique::afficherLegende(sf::RenderWindow& fenetre, float x, float largeur) const {
    struct ElementLegende {
        std::string nom;
        sf::Color couleur;
    };
    const ElementLegende items[4] = {
        {"Vivante", Couleurs::CELLULE_VIVANTE},
        {"Morte", Couleurs::CELLULE_MORTE},
        {"Obst. vivant", Couleurs::OBSTACLE_VIVANT},
        {"Obst. mort", Couleurs::OBSTACLE_MORT}};

    const float demi = largeur / 2.0f;
    for (int i = 0; i < 4; ++i) {
        const float ix = x + (i % 2 == 0 ? 0.0f : demi);
        const float iy = legendeY_ + (i < 2 ? 0.0f : 19.0f);

        dessinerBoite(fenetre, ix, iy + 2.0f, 11.0f, 11.0f,
                      items[i].couleur, Couleurs::BORDURE_GRILLE);

        sf::Text label(texteUtf8(items[i].nom), police_, 11);
        label.setFillColor(Couleurs::TEXTE_SECONDAIRE);
        label.setPosition(ix + 17.0f, iy + 1.0f);
        fenetre.draw(label);
    }
}

void ModeGraphique::afficherMessage(sf::RenderWindow& fenetre, float x, float largeur) const {
    const bool vide = message_.empty();
    const sf::Color bordure = vide ? Couleurs::CARTE_BORDURE
                                   : (messageErreur_ ? Couleurs::INFO_ERREUR
                                                     : Couleurs::INFO_SUCCES);
    dessinerBoite(fenetre, x, messageY_, largeur, 28.0f, Couleurs::CARTE_FOND, bordure);

    const std::string texteDefaut = mode3D_ ? "Glisser : tourner · Molette : zoom"
                                            : "Clic droit : gomme / pivoter";
    const std::string texteAffiche = vide ? texteDefaut : message_;
    sf::Text texte(texteUtf8(texteAffiche), police_, 11);
    texte.setFillColor(vide ? Couleurs::TEXTE_SECONDAIRE
                            : (messageErreur_ ? Couleurs::INFO_ERREUR
                                              : Couleurs::INFO_SUCCES));
    centrerTexte(texte, sf::FloatRect(x, messageY_, largeur, 28.0f));
    fenetre.draw(texte);
}

void ModeGraphique::afficherPanneau(sf::RenderWindow& fenetre, const Jeu& jeu) {
    const float panneauX = largeurZoneGrille_;
    const float x = panneauX + MARGE_PANNEAU;
    const float largeurUtile = LARGEUR_PANNEAU - 2.0f * MARGE_PANNEAU;

    sf::RectangleShape fondPanneau(sf::Vector2f(LARGEUR_PANNEAU, hauteurInterface_));
    fondPanneau.setPosition(panneauX, 0.0f);
    fondPanneau.setFillColor(Couleurs::FOND_PANNEAU);
    fenetre.draw(fondPanneau);

    sf::RectangleShape separateur(sf::Vector2f(1.0f, hauteurInterface_));
    separateur.setPosition(panneauX, 0.0f);
    separateur.setFillColor(Couleurs::SEPARATEUR);
    fenetre.draw(separateur);

    // En-tête : titre + pastille d'état
    sf::Text titre(texteUtf8("JEU DE LA VIE"), police_, 16);
    titre.setStyle(sf::Text::Bold);
    titre.setFillColor(Couleurs::TEXTE_PRINCIPAL);
    titre.setPosition(x, 15.0f);
    fenetre.draw(titre);

    const bool stableCourante = mode3D_ ? grille3D_.estStable() : jeu.estStable();
    std::string libelleEtat = "En pause";
    sf::Color couleurEtat = Couleurs::STATUT_PAUSE;
    if (stableCourante) {
        libelleEtat = "Stable";
        couleurEtat = Couleurs::STATUT_STABLE;
    } else if (!mode3D_ && limiteAtteinte_) {
        libelleEtat = "Limite";
        couleurEtat = Couleurs::INFO_ERREUR;
    } else if (enCours_) {
        libelleEtat = "En cours";
        couleurEtat = Couleurs::CELLULE_VIVANTE;
    }

    const sf::FloatRect zonePastille(x + largeurUtile - 92.0f, 13.0f, 92.0f, 22.0f);
    dessinerBoite(fenetre, zonePastille.left, zonePastille.top,
                  zonePastille.width, zonePastille.height,
                  Couleurs::CARTE_FOND, couleurEtat);
    sf::Text texteEtat(texteUtf8(libelleEtat), police_, 11);
    texteEtat.setStyle(sf::Text::Bold);
    texteEtat.setFillColor(couleurEtat);
    centrerTexte(texteEtat, zonePastille);
    fenetre.draw(texteEtat);

    afficherCarteStats(fenetre, jeu, x, largeurUtile);

    for (const Etiquette& et : etiquettes_) {
        sf::Text copie = et.texte;
        copie.move(x, 0.0f);
        fenetre.draw(copie);
    }

    const sf::Vector2f sourisLocale(positionSouris_.x - x, positionSouris_.y);
    for (const Bouton& bouton : boutons_) {
        bool actif = false;
        const bool desactive = mode3D_ && estCommandeUniquement2D(bouton.commande);
        sf::Color fond = desactive ? Couleurs::BOUTON_DESACTIVE : Couleurs::BOUTON_FOND;
        sf::Color bordure = desactive ? Couleurs::CARTE_BORDURE : Couleurs::BOUTON_BORDURE;
        sf::Color couleurTexte = desactive ? Couleurs::TEXTE_ATTENUE : Couleurs::TEXTE_PRINCIPAL;
        std::string nouveauLibelle;

        if (bouton.commande == Commande::Mode3D) {
            nouveauLibelle = mode3D_ ? "Vue 2D (V)" : "Vue 3D (V)";
            if (mode3D_) {
                fond = Couleurs::VIOLET_FOND;
                bordure = Couleurs::VIOLET_BORDURE;
                actif = true;
            }
        } else if (bouton.commande == Commande::LecturePause) {
            nouveauLibelle = enCours_ ? "Pause" : "Lecture";
            fond = enCours_ ? Couleurs::PAUSE_FOND : Couleurs::LECTURE_FOND;
            bordure = enCours_ ? Couleurs::PAUSE_BORDURE : Couleurs::LECTURE_BORDURE;
            actif = true;
        } else if (bouton.commande == Commande::Tore) {
            const bool tore = mode3D_ ? grille3D_.estTorique() : jeu.grille().estTorique();
            nouveauLibelle = tore ? "Tore : Oui (T)" : "Tore : Non (T)";
            actif = tore;
        } else if (bouton.commande == Commande::Regle) {
            nouveauLibelle = mode3D_ ? "Life 4555" : (regleHighLife_ ? "HighLife (B)" : "Conway (B)");
            if (!mode3D_ && regleHighLife_) {
                fond = Couleurs::VIOLET_FOND;
                bordure = Couleurs::VIOLET_BORDURE;
                actif = true;
            }
        } else if (bouton.commande == Commande::Pivoter) {
            nouveauLibelle = mode3D_
                ? (rendu3D_.rotationAuto() ? "Rot. auto : Oui" : "Rot. auto : Non")
                : "Pivoter (E)";
            actif = mode3D_ && rendu3D_.rotationAuto();
        } else if (bouton.commande == Commande::Quadrillage) {
            nouveauLibelle = afficherQuadrillage_ ? "Grille : Oui (G)" : "Grille : Non (G)";
        } else if (!mode3D_ && bouton.commande == Commande::Cellule) {
            actif = (motifSelectionne_ < 0 && !outilObstacle_);
        } else if (!mode3D_ && bouton.commande == Commande::Obstacle) {
            actif = outilObstacle_;
        } else if (!mode3D_ && bouton.commande == Commande::Motif) {
            actif = (bouton.indiceMotif == motifSelectionne_);
        }

        if (actif && fond == Couleurs::BOUTON_FOND) {
            fond = Couleurs::ACTIF_FOND;
            bordure = Couleurs::ACTIF_BORDURE;
        } else if (!actif && !desactive && !afficherAccueil_ &&
                   bouton.forme.getGlobalBounds().contains(sourisLocale)) {
            fond = Couleurs::BOUTON_SURVOL;
        }

        sf::RectangleShape forme = bouton.forme;
        forme.move(x, 0.0f);
        forme.setFillColor(fond);
        forme.setOutlineColor(bordure);
        fenetre.draw(forme);

        sf::Text texte = bouton.texte;
        texte.setFillColor(couleurTexte);
        if (!nouveauLibelle.empty()) {
            texte.setString(texteUtf8(nouveauLibelle));
            centrerTexte(texte, bouton.forme.getGlobalBounds());
        }
        texte.move(x, 0.0f);
        fenetre.draw(texte);
    }

    afficherLegende(fenetre, x, largeurUtile);
    afficherMessage(fenetre, x, largeurUtile);
}

void ModeGraphique::afficherPopUpAccueil(sf::RenderWindow& fenetre) {
    const float w = static_cast<float>(fenetre.getSize().x);
    const float h = static_cast<float>(fenetre.getSize().y);

    sf::RectangleShape voile(sf::Vector2f(w, h));
    voile.setFillColor(sf::Color(6, 11, 23, 210));
    fenetre.draw(voile);

    const float mw = std::min(640.0f, w - 40.0f);
    const float mh = std::min(545.0f, h - 40.0f);
    const float mx = std::floor((w - mw) / 2.0f);
    const float my = std::floor((h - mh) / 2.0f);
    zoneCarteAccueil_ = sf::FloatRect(mx, my, mw, mh);

    dessinerBoite(fenetre, mx, my, mw, mh, Couleurs::FOND_PANNEAU, Couleurs::ACTIF_BORDURE, 2.0f);
    dessinerBoite(fenetre, mx, my, mw, 58.0f, Couleurs::BOUTON_FOND, Couleurs::SEPARATEUR);

    sf::Text titre(texteUtf8("Bienvenue dans le Jeu de la vie"), police_, 18);
    titre.setStyle(sf::Text::Bold);
    titre.setFillColor(Couleurs::TEXTE_PRINCIPAL);
    titre.setPosition(mx + 22.0f, my + 10.0f);
    fenetre.draw(titre);

    sf::Text sousTitre(
        texteUtf8("Automate cellulaire inventé par John Horton Conway (1970)"),
        police_, 12);
    sousTitre.setFillColor(Couleurs::BORDURE_TORE);
    sousTitre.setPosition(mx + 22.0f, my + 34.0f);
    fenetre.draw(sousTitre);

    auto dessinerBloc = [&](const std::string& entete, const std::vector<std::string>& lignes,
                            float y, float hauteur) {
        const float bx = mx + 20.0f;
        const float bw = mw - 40.0f;
        dessinerBoite(fenetre, bx, y, bw, hauteur, Couleurs::CARTE_FOND, Couleurs::CARTE_BORDURE);

        sf::Text tEntete(texteUtf8(entete), police_, 11);
        tEntete.setStyle(sf::Text::Bold);
        tEntete.setFillColor(Couleurs::CELLULE_VIVANTE);
        tEntete.setPosition(bx + 14.0f, y + 8.0f);
        fenetre.draw(tEntete);

        float ly = y + 27.0f;
        for (const std::string& ligne : lignes) {
            sf::Text t(texteUtf8(ligne), police_, 12);
            t.setFillColor(Couleurs::TEXTE_PRINCIPAL);
            t.setPosition(bx + 14.0f, ly);
            fenetre.draw(t);
            ly += 18.0f;
        }
    };

    float cy = my + 72.0f;
    dessinerBloc("HISTOIRE & POURQUOI ÇA EXISTE", {
        "Créé en 1970 par le mathématicien John Conway et popularisé par Martin Gardner,",
        "ce « jeu sans joueur » démontre qu'à partir de règles locales très simples,",
        "des structures complexes (oscillateurs, vaisseaux, canons) émergent spontanément.",
        "Il sert de référence en informatique, physique et biologie pour l'auto-organisation."
    }, cy, 108.0f);
    cy += 118.0f;

    dessinerBloc("COMMENT ÇA FONCTIONNE (LES RÈGLES)", {
        "• Conway 2D (B3/S23) : survie avec 2 ou 3 voisines, naissance avec 3.",
        "• HighLife 2D (B36/S23) : survie avec 2 ou 3 voisines, naissance avec 3 ou 6.",
        "• Mode 3D (Life 4555) : cube 12x12x12 (26 voisines), survie à 4-5, naissance à 5.",
        "• Obstacles (O) : cellules figées à jamais, mais comptées si elles sont vivantes."
    }, cy, 108.0f);
    cy += 118.0f;

    dessinerBloc("PRISE EN MAIN RAPIDE", {
        "• En 2D : clic gauche dessine ou pose un motif · clic droit efface ou pivote (90°).",
        "• En 3D : cliquez « Vue 3D (V) », glissez pour tourner le cube, molette pour zoomer.",
        "• Espace : lecture/pause · N : pas à pas · T : tore · A : aléatoire · S : sauver.",
        "• H (ou bouton « Règles ») : rouvrir cette fenêtre explicative à tout moment."
    }, cy, 108.0f);

    const float bw = 220.0f;
    const float bh = 36.0f;
    boutonFermerAccueil_ = sf::FloatRect(std::floor(mx + (mw - bw) / 2.0f), my + mh - 50.0f, bw, bh);
    const bool survol = boutonFermerAccueil_.contains(positionSouris_);
    dessinerBoite(fenetre, boutonFermerAccueil_.left, boutonFermerAccueil_.top,
                  boutonFermerAccueil_.width, boutonFermerAccueil_.height,
                  survol ? Couleurs::LECTURE_HOVER : Couleurs::LECTURE_FOND,
                  Couleurs::LECTURE_BORDURE);

    sf::Text texteBouton(
        texteUtf8(premierLancement_ ? "Commencer (Entrée)" : "Reprendre (Entrée)"),
        police_, 13);
    texteBouton.setStyle(sf::Text::Bold);
    texteBouton.setFillColor(Couleurs::TEXTE_PRINCIPAL);
    centrerTexte(texteBouton, boutonFermerAccueil_);
    fenetre.draw(texteBouton);
}

void ModeGraphique::afficher(sf::RenderWindow& fenetre, const Jeu& jeu) {
    fenetre.clear(Couleurs::FOND_CANVAS);
    afficherGrille(fenetre, jeu);
    afficherPanneau(fenetre, jeu);
    if (afficherAccueil_) {
        afficherPopUpAccueil(fenetre);
    }

    const std::string titre = std::string("Jeu de la vie | ") +
                              (mode3D_ ? "3D" : "2D") + " | Iteration " +
                              std::to_string(mode3D_ ? grille3D_.iteration() : jeu.iteration()) +
                              " | Delai " + std::to_string(delaiMs_) + " ms";
    if (titre != dernierTitre_) {
        fenetre.setTitle(titre);
        dernierTitre_ = titre;
    }
    fenetre.display();
}

void ModeGraphique::executer(Jeu& jeu, int nombreIterationsMaximum) {
    nombreIterationsMaximum_ = nombreIterationsMaximum;
    budgetInitial_ = nombreIterationsMaximum;

    calculerGeometrie(jeu.grille());
    construireGrilleGraphique(jeu.grille());

    const unsigned int largeur = static_cast<unsigned int>(largeurZoneGrille_ + LARGEUR_PANNEAU);
    const unsigned int hauteur = static_cast<unsigned int>(hauteurInterface_);

    sf::RenderWindow fenetre(sf::VideoMode(largeur, hauteur), "Jeu de la vie",
                             sf::Style::Titlebar | sf::Style::Close);
    dernierTitre_.clear();
    fenetre.setFramerateLimit(60);
    fenetre.setKeyRepeatEnabled(false);
    sf::Clock horloge;
    sf::Clock horlogeRendu;

    while (fenetre.isOpen()) {
        const float dt = horlogeRendu.restart().asSeconds();

        sf::Event evenement;
        while (fenetre.pollEvent(evenement)) {
            traiterEvenement(evenement, fenetre, jeu);
        }

        if (glisserActif_ && !sf::Mouse::isButtonPressed(boutonGlisser_)) {
            glisserActif_ = false;
        }
        if (rotationCameraActive_ && !sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
            rotationCameraActive_ = false;
        }

        if (mode3D_ && !afficherAccueil_) {
            rendu3D_.mettreAJour(dt);
        }

        if (!afficherAccueil_ && enCours_ &&
            horloge.getElapsedTime().asMilliseconds() >= delaiMs_) {
            if (mode3D_) {
                if (!grille3D_.estStable()) {
                    grille3D_.iterer(REGLE_3D);
                    horloge.restart();
                }
            } else if (!jeu.estStable() && jeu.iteration() < nombreIterationsMaximum_) {
                jeu.iterer();
                horloge.restart();
            }
        }

        if (mode3D_) {
            if (grille3D_.estStable()) {
                enCours_ = false;
            }
        } else {
            if (jeu.estStable()) {
                enCours_ = false;
            }
            if (jeu.iteration() >= nombreIterationsMaximum_) {
                limiteAtteinte_ = true;
                enCours_ = false;
            }
        }

        afficher(fenetre, jeu);
    }

    std::cout << "Mode graphique terminé à l'itération "
              << (mode3D_ ? grille3D_.iteration() : jeu.iteration()) << ".\n";
}
