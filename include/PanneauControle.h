#pragma once

#include "Motif.h"

#include <SFML/Graphics.hpp>

#include <string>
#include <vector>

// Panneau latéral droit : carte de statistiques, boutons de commande,
// légende des couleurs et bandeau de message.
class PanneauControle {
public:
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

    // Instantané des informations affichées dans le panneau (découplé du modèle).
    struct EtatAffichage {
        bool mode3D = false;
        bool enCours = false;
        bool stable = false;
        bool limiteAtteinte = false;
        bool accueilOuvert = false;
        int iteration = 0;
        int vivantes = 0;
        int delaiMs = 100;
        std::string libelleDim;
        std::string valeurDim;
        bool torique = false;
        bool regleHighLife = false;
        bool rotationAuto = false;
        bool quadrillage = true;
        bool outilObstacle = false;
        int motifSelectionne = -1;
        std::string message;
        bool messageErreur = false;
    };

    void construire(const sf::Font& police, const std::vector<Motif>& motifs);
    float hauteurMin() const;

    bool detecterClic(sf::Vector2f position, float panneauX,
                      Commande& commande, int& indiceMotif) const;

    void afficher(sf::RenderWindow& fenetre, const sf::Font& police,
                  float panneauX, float hauteurFenetre,
                  sf::Vector2f positionSouris, const EtatAffichage& etat) const;

private:
    struct Bouton {
        sf::RectangleShape forme;
        sf::Text texte;
        Commande commande = Commande::Cellule;
        int indiceMotif = -1;
    };

    std::vector<Bouton> boutons_;
    std::vector<sf::Text> etiquettes_;
    float carteStatsY_ = 0.0f;
    float legendeY_ = 0.0f;
    float messageY_ = 0.0f;
    float hauteurMin_ = 640.0f;

    void ajouterSection(const sf::Font& police, const std::string& titre, float x, float& y);
    void ajouterBouton(const sf::Font& police, const std::string& libelle,
                       Commande commande, int indiceMotif, float x, float y, float largeur);

    void afficherCarteStats(sf::RenderWindow& fenetre, const sf::Font& police,
                            float x, float largeur, const EtatAffichage& etat) const;
    void afficherLegende(sf::RenderWindow& fenetre, const sf::Font& police,
                         float x, float largeur) const;
    void afficherMessage(sf::RenderWindow& fenetre, const sf::Font& police,
                         float x, float largeur, const EtatAffichage& etat) const;

    static bool estCommandeUniquement2D(Commande commande);
};
