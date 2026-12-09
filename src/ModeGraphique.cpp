#include "ModeGraphique.h"

#include "FichierGrille.h"
#include "Regle.h"
#include "StyleUi.h"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {
const std::string FICHIER_SAUVEGARDE = "sauvegarde.txt";
}  // namespace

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

PanneauControle::EtatAffichage ModeGraphique::construireEtatPanneau(const Jeu& jeu) const {
    PanneauControle::EtatAffichage etat;
    etat.mode3D = mode3D_;
    etat.enCours = enCours_;
    etat.stable = mode3D_ ? grille3D_.estStable() : jeu.estStable();
    etat.limiteAtteinte = limiteAtteinte_;
    etat.accueilOuvert = accueil_.estOuverte();
    etat.iteration = mode3D_ ? grille3D_.iteration() : jeu.iteration();
    etat.vivantes = mode3D_ ? grille3D_.compterVivantes() : jeu.grille().compterVivantes();
    etat.delaiMs = delaiMs_;
    etat.libelleDim = mode3D_ ? "Cube 3D" : "Grille";
    etat.valeurDim = mode3D_
        ? (std::to_string(grille3D_.taille()) + "x" + std::to_string(grille3D_.taille()) +
           "x" + std::to_string(grille3D_.taille()))
        : (std::to_string(jeu.grille().lignes()) + " x " + std::to_string(jeu.grille().colonnes()));
    etat.torique = mode3D_ ? grille3D_.estTorique() : jeu.grille().estTorique();
    etat.regleHighLife = regleHighLife_;
    etat.rotationAuto = rendu3D_.rotationAuto();
    etat.quadrillage = vue2D_.afficherQuadrillage();
    etat.outilObstacle = outilObstacle_;
    etat.motifSelectionne = motifSelectionne_;
    etat.message = message_;
    etat.messageErreur = messageErreur_;
    return etat;
}

void ModeGraphique::executerCommande(PanneauControle::Commande commande, int indiceMotif,
                                     Jeu& jeu) {
    using Commande = PanneauControle::Commande;
    switch (commande) {
    case Commande::Mode3D:
        basculerMode3D(jeu);
        break;
    case Commande::Aide:
        glisserActif_ = false;
        rotationCameraActive_ = false;
        accueil_.ouvrir(enCours_);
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
        selectionnerMotif(indiceMotif);
        break;
    case Commande::Pivoter:
        pivoterMotif();
        break;
    case Commande::Quadrillage:
        if (mode3D_) {
            definirMessage("Quadrillage réservé à la vue 2D", true);
        } else {
            vue2D_.basculerQuadrillage(jeu.grille());
        }
        break;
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
        grille3D_.iterer(regle3D_);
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
    regleHighLife_ = !regleHighLife_;
    if (regleHighLife_) {
        jeu.definirRegle(regleHighLifeObj_);
    } else {
        jeu.definirRegle(regleConway_);
    }
    enCours_ = false;
    glisserActif_ = false;
    prolongerBudgetSiLimite(jeu);
    definirMessage(regleHighLife_ ? "Règle : HighLife (B36/S23)" : "Règle : Conway (B3/S23)");
}

void ModeGraphique::traiterTouche(sf::Keyboard::Key touche, Jeu& jeu) {
    using Commande = PanneauControle::Commande;
    switch (touche) {
    case sf::Keyboard::H:       executerCommande(Commande::Aide, -1, jeu); break;
    case sf::Keyboard::V:       executerCommande(Commande::Mode3D, -1, jeu); break;
    case sf::Keyboard::Space:   executerCommande(Commande::LecturePause, -1, jeu); break;
    case sf::Keyboard::N:
    case sf::Keyboard::Right:   executerCommande(Commande::Pas, -1, jeu); break;
    case sf::Keyboard::Add:
    case sf::Keyboard::Equal:   executerCommande(Commande::VitessePlus, -1, jeu); break;
    case sf::Keyboard::Subtract:
    case sf::Keyboard::Hyphen:  executerCommande(Commande::VitesseMoins, -1, jeu); break;
    case sf::Keyboard::R:       executerCommande(Commande::Reinitialiser, -1, jeu); break;
    case sf::Keyboard::C:       executerCommande(Commande::Effacer, -1, jeu); break;
    case sf::Keyboard::A:       executerCommande(Commande::Aleatoire, -1, jeu); break;
    case sf::Keyboard::S:       executerCommande(Commande::Sauvegarder, -1, jeu); break;
    case sf::Keyboard::T:       executerCommande(Commande::Tore, -1, jeu); break;
    case sf::Keyboard::B:       executerCommande(Commande::Regle, -1, jeu); break;
    case sf::Keyboard::E:       executerCommande(Commande::Pivoter, -1, jeu); break;
    case sf::Keyboard::G:       executerCommande(Commande::Quadrillage, -1, jeu); break;
    case sf::Keyboard::Num0:
    case sf::Keyboard::Numpad0: executerCommande(Commande::Cellule, -1, jeu); break;
    case sf::Keyboard::O:       executerCommande(Commande::Obstacle, -1, jeu); break;
    case sf::Keyboard::Num1:
    case sf::Keyboard::Numpad1: executerCommande(Commande::Motif, 0, jeu); break;
    case sf::Keyboard::Num2:
    case sf::Keyboard::Numpad2: executerCommande(Commande::Motif, 1, jeu); break;
    case sf::Keyboard::Num3:
    case sf::Keyboard::Numpad3: executerCommande(Commande::Motif, 2, jeu); break;
    case sf::Keyboard::Num4:
    case sf::Keyboard::Numpad4: executerCommande(Commande::Motif, 3, jeu); break;
    case sf::Keyboard::Num5:
    case sf::Keyboard::Numpad5: executerCommande(Commande::Motif, 4, jeu); break;
    case sf::Keyboard::Num6:
    case sf::Keyboard::Numpad6: executerCommande(Commande::Motif, 5, jeu); break;
    default:                    break;
    }
}

void ModeGraphique::traiterClicGrille(sf::Vector2f position, sf::Mouse::Button bouton, Jeu& jeu) {
    int ligne = 0;
    int colonne = 0;
    if (!vue2D_.celluleSousSouris(jeu.grille(), position, ligne, colonne)) {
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
    if (!vue2D_.celluleSousSouris(jeu.grille(), position, ligne, colonne)) {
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

void ModeGraphique::traiterClicSouris(sf::Vector2f pos, sf::Mouse::Button bouton, Jeu& jeu) {
    positionSouris_ = pos;
    glisserActif_ = false;
    rotationCameraActive_ = false;

    if (bouton == sf::Mouse::Right && !mode3D_) {
        traiterClicGrille(pos, sf::Mouse::Right, jeu);
        return;
    }
    if (bouton != sf::Mouse::Left) {
        return;
    }

    PanneauControle::Commande cmd = PanneauControle::Commande::Cellule;
    int indiceMotif = -1;
    if (panneau_.detecterClic(pos, vue2D_.largeurZone(), cmd, indiceMotif)) {
        executerCommande(cmd, indiceMotif, jeu);
    } else if (mode3D_ && pos.x < vue2D_.largeurZone()) {
        rotationCameraActive_ = true;
        dernierePosCamera_ = pos;
    } else {
        traiterClicGrille(pos, sf::Mouse::Left, jeu);
    }
}

void ModeGraphique::traiterMouvementSouris(Jeu& jeu) {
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

    if (accueil_.estOuverte()) {
        accueil_.traiterEvenement(evenement, enCours_);
        return;
    }

    if (evenement.type == sf::Event::KeyPressed) {
        traiterTouche(evenement.key.code, jeu);
    } else if (evenement.type == sf::Event::MouseWheelScrolled && mode3D_) {
        if (positionSouris_.x < vue2D_.largeurZone()) {
            rendu3D_.zoomer(evenement.mouseWheelScroll.delta);
        }
    } else if (evenement.type == sf::Event::MouseButtonPressed) {
        const sf::Vector2f pos(static_cast<float>(evenement.mouseButton.x),
                               static_cast<float>(evenement.mouseButton.y));
        traiterClicSouris(pos, evenement.mouseButton.button, jeu);
    } else if (evenement.type == sf::Event::MouseMoved) {
        traiterMouvementSouris(jeu);
    } else if (evenement.type == sf::Event::MouseButtonReleased) {
        if (evenement.mouseButton.button == sf::Mouse::Left) {
            rotationCameraActive_ = false;
        }
        if (evenement.mouseButton.button == boutonGlisser_) {
            glisserActif_ = false;
        }
    }
}

void ModeGraphique::afficherZoneSimulation(sf::RenderWindow& fenetre, const Jeu& jeu) {
    using namespace StyleUi;
    if (mode3D_) {
        const float w = vue2D_.largeurZone() - 2.0f * MARGE_GRILLE;
        const float h = vue2D_.hauteurZone() - 2.0f * MARGE_GRILLE;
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

    vue2D_.afficher(fenetre, jeu.grille());
    if (!accueil_.estOuverte()) {
        const Motif* motif = (motifSelectionne_ >= 0)
            ? &motifs_[static_cast<std::size_t>(motifSelectionne_)]
            : nullptr;
        vue2D_.afficherApercuSurvol(fenetre, jeu.grille(), positionSouris_,
                                    outilObstacle_, motif);
    }
}

void ModeGraphique::afficher(sf::RenderWindow& fenetre, const Jeu& jeu) {
    fenetre.clear(StyleUi::Couleurs::FOND_CANVAS);
    afficherZoneSimulation(fenetre, jeu);
    panneau_.afficher(fenetre, police_, vue2D_.largeurZone(), vue2D_.hauteurZone(),
                      positionSouris_, construireEtatPanneau(jeu));
    if (accueil_.estOuverte()) {
        accueil_.afficher(fenetre, police_, positionSouris_);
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

    panneau_.construire(police_, motifs_);
    vue2D_.calculerGeometrie(jeu.grille(), panneau_.hauteurMin());

    const unsigned int largeur =
        static_cast<unsigned int>(vue2D_.largeurZone() + StyleUi::LARGEUR_PANNEAU);
    const unsigned int hauteur = static_cast<unsigned int>(vue2D_.hauteurZone());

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

        if (mode3D_ && !accueil_.estOuverte()) {
            rendu3D_.mettreAJour(dt);
        }

        if (!accueil_.estOuverte() && enCours_ &&
            horloge.getElapsedTime().asMilliseconds() >= delaiMs_) {
            if (mode3D_) {
                if (!grille3D_.estStable()) {
                    grille3D_.iterer(regle3D_);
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
