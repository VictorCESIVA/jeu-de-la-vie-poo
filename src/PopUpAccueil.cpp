#include "PopUpAccueil.h"

#include "StyleUi.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace {

void dessinerBloc(sf::RenderWindow& fenetre, const sf::Font& police,
                  const std::string& entete, const std::vector<std::string>& lignes,
                  float x, float y, float largeur, float hauteur) {
    using namespace StyleUi;
    dessinerBoite(fenetre, x, y, largeur, hauteur, Couleurs::CARTE_FOND, Couleurs::CARTE_BORDURE);

    sf::Text tEntete(texteUtf8(entete), police, 11);
    tEntete.setStyle(sf::Text::Bold);
    tEntete.setFillColor(Couleurs::CELLULE_VIVANTE);
    tEntete.setPosition(x + 14.0f, y + 8.0f);
    fenetre.draw(tEntete);

    float ly = y + 27.0f;
    for (const std::string& ligne : lignes) {
        sf::Text t(texteUtf8(ligne), police, 12);
        t.setFillColor(Couleurs::TEXTE_PRINCIPAL);
        t.setPosition(x + 14.0f, ly);
        fenetre.draw(t);
        ly += 18.0f;
    }
}

}  // namespace

bool PopUpAccueil::estOuverte() const {
    return ouverte_;
}

void PopUpAccueil::ouvrir(bool& enCours) {
    if (ouverte_) {
        return;
    }
    etaitEnCoursAvantAide_ = enCours;
    enCours = false;
    ouverte_ = true;
}

void PopUpAccueil::fermer(bool& enCours) {
    if (!ouverte_) {
        return;
    }
    ouverte_ = false;
    if (premierLancement_) {
        premierLancement_ = false;
        enCours = true;
    } else {
        enCours = etaitEnCoursAvantAide_;
    }
}

void PopUpAccueil::traiterEvenement(const sf::Event& evenement, bool& enCours) {
    if (evenement.type == sf::Event::KeyPressed) {
        const sf::Keyboard::Key touche = evenement.key.code;
        if (touche == sf::Keyboard::Return || touche == sf::Keyboard::Escape ||
            touche == sf::Keyboard::Space || touche == sf::Keyboard::H) {
            fermer(enCours);
        }
    } else if (evenement.type == sf::Event::MouseButtonPressed &&
               evenement.mouseButton.button == sf::Mouse::Left) {
        const sf::Vector2f pos(static_cast<float>(evenement.mouseButton.x),
                               static_cast<float>(evenement.mouseButton.y));
        if (boutonFermer_.contains(pos) || !zoneCarte_.contains(pos)) {
            fermer(enCours);
        }
    }
}

void PopUpAccueil::afficher(sf::RenderWindow& fenetre, const sf::Font& police,
                            sf::Vector2f positionSouris) {
    using namespace StyleUi;
    const float w = static_cast<float>(fenetre.getSize().x);
    const float h = static_cast<float>(fenetre.getSize().y);

    sf::RectangleShape voile(sf::Vector2f(w, h));
    voile.setFillColor(sf::Color(6, 11, 23, 210));
    fenetre.draw(voile);

    const float mw = std::min(640.0f, w - 40.0f);
    const float mh = std::min(545.0f, h - 40.0f);
    const float mx = std::floor((w - mw) / 2.0f);
    const float my = std::floor((h - mh) / 2.0f);
    zoneCarte_ = sf::FloatRect(mx, my, mw, mh);

    dessinerBoite(fenetre, mx, my, mw, mh, Couleurs::FOND_PANNEAU, Couleurs::ACTIF_BORDURE, 2.0f);
    dessinerBoite(fenetre, mx, my, mw, 58.0f, Couleurs::BOUTON_FOND, Couleurs::SEPARATEUR);

    sf::Text titre(texteUtf8("Bienvenue dans le Jeu de la vie"), police, 18);
    titre.setStyle(sf::Text::Bold);
    titre.setFillColor(Couleurs::TEXTE_PRINCIPAL);
    titre.setPosition(mx + 22.0f, my + 10.0f);
    fenetre.draw(titre);

    sf::Text sousTitre(
        texteUtf8("Automate cellulaire inventé par John Horton Conway (1970)"),
        police, 12);
    sousTitre.setFillColor(Couleurs::BORDURE_TORE);
    sousTitre.setPosition(mx + 22.0f, my + 34.0f);
    fenetre.draw(sousTitre);

    const float bx = mx + 20.0f;
    const float bwBloc = mw - 40.0f;
    float cy = my + 72.0f;

    dessinerBloc(fenetre, police, "HISTOIRE & POURQUOI ÇA EXISTE", {
        "Créé en 1970 par le mathématicien John Conway et popularisé par Martin Gardner,",
        "ce « jeu sans joueur » démontre qu'à partir de règles locales très simples,",
        "des structures complexes (oscillateurs, vaisseaux, canons) émergent spontanément.",
        "Il sert de référence en informatique, physique et biologie pour l'auto-organisation."
    }, bx, cy, bwBloc, 108.0f);
    cy += 118.0f;

    dessinerBloc(fenetre, police, "COMMENT ÇA FONCTIONNE (LES RÈGLES)", {
        "• Conway 2D (B3/S23) : survie avec 2 ou 3 voisines, naissance avec 3.",
        "• HighLife 2D (B36/S23) : survie avec 2 ou 3 voisines, naissance avec 3 ou 6.",
        "• Mode 3D (Life 4555) : cube 12x12x12 (26 voisines), survie à 4-5, naissance à 5.",
        "• Obstacles (O) : cellules figées à jamais, mais comptées si elles sont vivantes."
    }, bx, cy, bwBloc, 108.0f);
    cy += 118.0f;

    dessinerBloc(fenetre, police, "PRISE EN MAIN RAPIDE", {
        "• En 2D : clic gauche dessine ou pose un motif · clic droit efface ou pivote (90°).",
        "• En 3D : cliquez « Vue 3D (V) », glissez pour tourner le cube, molette pour zoomer.",
        "• Espace : lecture/pause · N : pas à pas · T : tore · A : aléatoire · S : sauver.",
        "• H (ou bouton « Règles ») : rouvrir cette fenêtre explicative à tout moment."
    }, bx, cy, bwBloc, 108.0f);

    const float bw = 220.0f;
    const float bh = 36.0f;
    boutonFermer_ = sf::FloatRect(std::floor(mx + (mw - bw) / 2.0f), my + mh - 50.0f, bw, bh);
    const bool survol = boutonFermer_.contains(positionSouris);
    dessinerBoite(fenetre, boutonFermer_.left, boutonFermer_.top,
                  boutonFermer_.width, boutonFermer_.height,
                  survol ? Couleurs::LECTURE_HOVER : Couleurs::LECTURE_FOND,
                  Couleurs::LECTURE_BORDURE);

    sf::Text texteBouton(
        texteUtf8(premierLancement_ ? "Commencer (Entrée)" : "Reprendre (Entrée)"),
        police, 13);
    texteBouton.setStyle(sf::Text::Bold);
    texteBouton.setFillColor(Couleurs::TEXTE_PRINCIPAL);
    centrerTexte(texteBouton, boutonFermer_);
    fenetre.draw(texteBouton);
}
