#pragma once

#include "Grille3D.h"
#include "Jeu.h"
#include "Rendu3D.h"

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

class ModeGraphique {
public:
    explicit ModeGraphique(int delaiMs);
    void executer(Jeu& jeu, int nombreIterationsMaximum);

private:
    enum class Commande {
        Mode3D,
        Aide,
        LecturePause,
        Pas,
        VitesseMoins,
        VitessePlus,
        Reinitialiser,
        Effacer,
        Aleatoire,
        Sauvegarder,
        Tore,
        Regle,
        Cellule,
        Obstacle,
        Motif,
        Pivoter,
        Quadrillage
    };

    struct Bouton {
        sf::RectangleShape forme;
        sf::Text texte;
        Commande commande = Commande::Cellule;
        int indiceMotif = -1;
    };

    struct Etiquette {
        sf::Text texte;
    };

    int delaiMs_;
    std::vector<Motif> motifs_;
    sf::Font police_;
    std::vector<Bouton> boutons_;
    std::vector<Etiquette> etiquettes_;
    sf::VertexArray cellules_{sf::Quads};

    // Mode 3D et pop-up d'accueil
    Grille3D grille3D_{12};
    Rendu3D rendu3D_;
    bool mode3D_ = false;
    bool afficherAccueil_ = true;
    bool premierLancement_ = true;
    bool etaitEnCoursAvantAide_ = false;
    sf::FloatRect zoneCarteAccueil_;
    sf::FloatRect boutonFermerAccueil_;

    // Dimensions et placement calculés pour la fenêtre courante
    float tailleCellule_ = 16.0f;
    float origineGrilleX_ = 0.0f;
    float origineGrilleY_ = 0.0f;
    float largeurZoneGrille_ = 0.0f;
    float hauteurInterface_ = 0.0f;
    float carteStatsY_ = 0.0f;
    float legendeY_ = 0.0f;
    float messageY_ = 0.0f;

    // État de l'outil et de la simulation
    int motifSelectionne_ = -1;
    bool outilObstacle_ = false;
    bool regleHighLife_ = false;
    bool afficherQuadrillage_ = true;
    int nombreIterationsMaximum_ = 0;
    int budgetInitial_ = 0;
    bool enCours_ = false;
    bool limiteAtteinte_ = false;

    // Suivi souris (édition 2D et rotation caméra 3D)
    bool glisserActif_ = false;
    bool etatGlisser_ = false;
    sf::Mouse::Button boutonGlisser_ = sf::Mouse::Left;
    int derniereLigneGlisser_ = -1;
    int derniereColonneGlisser_ = -1;
    bool rotationCameraActive_ = false;
    sf::Vector2f dernierePosCamera_{0.0f, 0.0f};
    sf::Vector2f positionSouris_{-1.0f, -1.0f};

    std::string message_;
    bool messageErreur_ = false;
    std::string dernierTitre_;

    void chargerPolice();
    void calculerGeometrie(const Grille& grille);
    void construireGrilleGraphique(const Grille& grille);
    void construireInterface();
    void ajouterEtiquetteSection(const std::string& titre, float x, float& y);
    void ajouterBouton(const std::string& libelle, Commande commande,
                       int indiceMotif, float x, float y, float largeur);

    void afficher(sf::RenderWindow& fenetre, const Jeu& jeu);
    void afficherGrille(sf::RenderWindow& fenetre, const Jeu& jeu);
    void afficherApercuSurvol(sf::RenderWindow& fenetre, const Jeu& jeu) const;
    void afficherPanneau(sf::RenderWindow& fenetre, const Jeu& jeu);
    void afficherCarteStats(sf::RenderWindow& fenetre, const Jeu& jeu, float x, float largeur) const;
    void afficherLegende(sf::RenderWindow& fenetre, float x, float largeur) const;
    void afficherMessage(sf::RenderWindow& fenetre, float x, float largeur) const;
    void afficherPopUpAccueil(sf::RenderWindow& fenetre);

    void traiterEvenement(const sf::Event& evenement, sf::RenderWindow& fenetre, Jeu& jeu);
    void traiterEvenementAccueil(const sf::Event& evenement);
    void traiterTouche(sf::Keyboard::Key touche, Jeu& jeu);
    bool traiterClicBouton(sf::Vector2f position, Jeu& jeu);
    void traiterClicGrille(sf::Vector2f position, sf::Mouse::Button bouton, Jeu& jeu);
    void traiterGlisser(sf::Vector2f position, Jeu& jeu);

    bool celluleSousSouris(const Grille& grille, sf::Vector2f position,
                           int& ligne, int& colonne) const;
    void definirMessage(const std::string& texte, bool erreur = false);
    void prolongerBudgetSiLimite(const Jeu& jeu);
    void ouvrirAccueil();
    void fermerAccueil();
    void basculerMode3D(const Jeu& jeu);
    void basculerLecture(const Jeu& jeu);
    void avancer(Jeu& jeu);
    void reinitialiser(Jeu& jeu);
    void effacer(Jeu& jeu);
    void remplirAleatoire(Jeu& jeu);
    void sauvegarder(const Jeu& jeu);
    void changerDelai(int variation);
    void selectionnerCellule();
    void selectionnerObstacle();
    void selectionnerMotif(int indice);
    void pivoterMotif();
    void basculerTorique(Jeu& jeu);
    void basculerRegle(Jeu& jeu);
    void basculerQuadrillage(const Grille& grille);
    static bool estCommandeUniquement2D(Commande commande);
};
