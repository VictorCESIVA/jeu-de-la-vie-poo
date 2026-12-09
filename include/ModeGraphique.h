#pragma once

#include "Grille3D.h"
#include "Jeu.h"
#include "PanneauControle.h"
#include "PopUpAccueil.h"
#include "Rendu3D.h"
#include "VueGrille2D.h"

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

// Orchestre la boucle graphique SFML et relie le modèle (Jeu / Grille3D)
// aux quatre composants visuels : VueGrille2D, Rendu3D, PanneauControle et PopUpAccueil.
class ModeGraphique {
public:
    explicit ModeGraphique(int delaiMs);
    void executer(Jeu& jeu, int nombreIterationsMaximum);

private:
    int delaiMs_;
    std::vector<Motif> motifs_;
    sf::Font police_;

    // Règles gardées en attributs pour que Jeu::regle_ pointe toujours sur un objet vivant
    RegleConway regleConway_;
    RegleHighLife regleHighLifeObj_;
    Regle3D regle3D_;

    // Composants d'affichage découplés
    VueGrille2D vue2D_;
    Grille3D grille3D_{12};
    Rendu3D rendu3D_;
    PanneauControle panneau_;
    PopUpAccueil accueil_;

    // État courant de la simulation et des outils
    bool mode3D_ = false;
    int motifSelectionne_ = -1;
    bool outilObstacle_ = false;
    bool regleHighLife_ = false;
    int nombreIterationsMaximum_ = 0;
    int budgetInitial_ = 0;
    bool enCours_ = false;
    bool limiteAtteinte_ = false;

    // Suivi souris (dessin au glisser 2D et rotation caméra 3D)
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
    void definirMessage(const std::string& texte, bool erreur = false);
    void prolongerBudgetSiLimite(const Jeu& jeu);
    PanneauControle::EtatAffichage construireEtatPanneau(const Jeu& jeu) const;

    void executerCommande(PanneauControle::Commande commande, int indiceMotif, Jeu& jeu);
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

    void traiterEvenement(const sf::Event& evenement, sf::RenderWindow& fenetre, Jeu& jeu);
    void traiterClicSouris(sf::Vector2f position, sf::Mouse::Button bouton, Jeu& jeu);
    void traiterMouvementSouris(Jeu& jeu);
    void traiterTouche(sf::Keyboard::Key touche, Jeu& jeu);
    void traiterClicGrille(sf::Vector2f position, sf::Mouse::Button bouton, Jeu& jeu);
    void traiterGlisser(sf::Vector2f position, Jeu& jeu);

    void afficherZoneSimulation(sf::RenderWindow& fenetre, const Jeu& jeu);
    void afficher(sf::RenderWindow& fenetre, const Jeu& jeu);
};
