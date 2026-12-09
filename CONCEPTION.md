# Jeu de la vie — Conception UML

## Diagramme de classes

```mermaid
classDiagram
    class Jeu {
        -grille_ : Grille
        -initiale_ : Grille
        -regle_ : const Regle*
        -iteration_ : int
        -stable_ : bool
        +iterer() void
        +iteration() int
        +estStable() bool
        +grille() const Grille&
        +definirRegle(regle) void
        +basculerCellule(ligne, colonne) void
        +modifierCellule(ligne, colonne, vivante) void
        +definirTorique(torique) void
        +basculerObstacle(ligne, colonne) void
        +remplirAleatoire(probabiliteVivante) void
        +effacer() void
        +reinitialiser() void
        +placerMotif(motif, ligneCentre, colonneCentre) bool
    }
    class Grille {
        -lignes_ : int
        -colonnes_ : int
        -torique_ : bool
        -cellules_ : vector
        -compterVoisinesVivantes(ligne, colonne) int
        -indice(ligne, colonne) size_t
        -verifierCoordonnees(ligne, colonne) void
        -calculerEtatsSuivants(regle, debut, fin, prochainsEtats) void
        +lignes() int
        +colonnes() int
        +compterVivantes() int
        +estVivante(ligne, colonne) bool
        +estObstacle(ligne, colonne) bool
        +estTorique() bool
        +definirTorique(torique) void
        +modifierCellule(ligne, colonne, vivante) void
        +basculerCellule(ligne, colonne) void
        +modifierObstacle(ligne, colonne, obstacle) void
        +basculerObstacle(ligne, colonne) void
        +remplirAleatoire(probabiliteVivante) void
        +effacer() void
        +evoluer(regle) bool
        +aMemesEtats(autre) bool
    }
    class Motif {
        -nom_ : string
        -cellules_ : vector
        +Motif(nom, cellules)
        +nom() string
        +lignes() int
        +colonnes() int
        +estVivante(ligne, colonne) bool
        +pivoter() Motif
        +predefinis()$ vector
    }
    class Cellule {
        -etat_ : EtatCellule
        -obstacle_ : bool
        +estVivante() bool
        +changerEtat(vivante) void
        +estObstacle() bool
        +definirObstacle(obstacle) void
    }
    class EtatCellule {
        <<abstract>>
        +estVivante() bool
        +cloner() EtatCellule
    }
    class EtatVivant {
        +estVivante() bool
        +cloner() EtatCellule
    }
    class EtatMort {
        +estVivante() bool
        +cloner() EtatCellule
    }
    class Regle {
        <<abstract>>
        +doitEtreVivante(vivante, voisines) bool
    }
    class RegleConway {
        +doitEtreVivante(vivante, voisines) bool
    }
    class RegleHighLife {
        +doitEtreVivante(vivante, voisines) bool
    }
    class Regle3D {
        +doitEtreVivante(vivante, voisines) bool
    }
    class Grille3D {
        -taille_ : int
        -torique_ : bool
        -cellules_ : vector
        -initiale_ : vector
        -iteration_ : int
        -stable_ : bool
        +taille() int
        +iteration() int
        +estStable() bool
        +estTorique() bool
        +estVivante(x, y, z) bool
        +modifierCellule(x, y, z, vivante) void
        +definirTorique(torique) void
        +compterVivantes() int
        +compterVoisinesVivantes(x, y, z) int
        +iterer(regle) void
        +effacer() void
        +remplirAleatoire(probabilite) void
        +chargerDemo() void
        +reinitialiser() void
    }
    class Rendu3D {
        -angleY_ : float
        -angleX_ : float
        -distance_ : float
        -rotationAuto_ : bool
        +tourner(deltaX, deltaY) void
        +zoomer(deltaMolette) void
        +basculerRotationAuto() void
        +rotationAuto() bool
        +mettreAJour(dtSecondes) void
        +afficher(fenetre, grille, zone) void
    }
    class FichierGrille {
        +lire(chemin)$ Grille
        +ecrire(grille, chemin)$ void
    }
    class ModeConsole {
        +executer(jeu, chemin, iterations)$ void
    }
    class VueGrille2D {
        -cellules_ : sf::VertexArray
        -tailleCellule_ : float
        -origineX_ : float
        -origineY_ : float
        -largeurZone_ : float
        -hauteurZone_ : float
        -afficherQuadrillage_ : bool
        +calculerGeometrie(grille, hauteurMin) void
        +reconstruire(grille) void
        +basculerQuadrillage(grille) void
        +celluleSousSouris(grille, position, ligne, colonne) bool
        +afficher(fenetre, grille) void
        +afficherApercuSurvol(fenetre, grille, souris, obstacle, motif) void
    }
    class PanneauControle {
        -boutons_ : vector
        -etiquettes_ : vector
        +construire(police, motifs) void
        +hauteurMin() float
        +detecterClic(position, panneauX, commande, indiceMotif) bool
        +afficher(fenetre, police, panneauX, hauteur, souris, etat) void
    }
    class PopUpAccueil {
        -ouverte_ : bool
        -premierLancement_ : bool
        +estOuverte() bool
        +ouvrir(enCours) void
        +fermer(enCours) void
        +traiterEvenement(evenement, enCours) void
        +afficher(fenetre, police, souris) void
    }
    class ModeGraphique {
        -delaiMs_ : int
        -motifs_ : vector
        -police_ : sf::Font
        -vue2D_ : VueGrille2D
        -grille3D_ : Grille3D
        -rendu3D_ : Rendu3D
        -panneau_ : PanneauControle
        -accueil_ : PopUpAccueil
        -mode3D_ : bool
        -motifSelectionne_ : int
        -outilObstacle_ : bool
        -regleHighLife_ : bool
        -nombreIterationsMaximum_ : int
        -budgetInitial_ : int
        -enCours_ : bool
        -limiteAtteinte_ : bool
        +ModeGraphique(delaiMs)
        +executer(jeu, iterationsMaximum) void
        -executerCommande(commande, indiceMotif, jeu) void
        -traiterEvenement(evenement, fenetre, jeu) void
        -traiterTouche(touche, jeu) void
        -traiterClicGrille(position, bouton, jeu) void
        -traiterGlisser(position, jeu) void
        -afficher(fenetre, jeu) void
    }
    class Tests {
        -verifierGrille(initiale, attendue, iterations)$ bool
        +executer()$ int
    }
    class TestsFichiers {
        +executer()$ bool
    }
    class TestsExtensions {
        +executer()$ bool
    }

    Jeu "1" *-- "2" Grille : courante et initiale
    Jeu "1" o-- "1" Regle : utilise
    Jeu ..> Motif : place
    Grille "1" *-- "1..*" Cellule : contient
    Cellule "1" *-- "1" EtatCellule : possède
    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    Regle <|-- RegleConway
    Regle <|-- RegleHighLife
    Regle <|-- Regle3D
    Grille ..> Regle : utilise
    Grille3D ..> Regle : utilise
    FichierGrille ..> Grille : lit et écrit
    ModeConsole ..> Jeu : pilote
    ModeGraphique ..> Jeu : pilote et édite, tore, règle et obstacles
    ModeGraphique "1" *-- "1" VueGrille2D : affiche la grille 2D
    ModeGraphique "1" *-- "1" PanneauControle : affiche les contrôles
    ModeGraphique "1" *-- "1" PopUpAccueil : affiche l'accueil
    ModeGraphique "1" *-- "1" Grille3D : simule en 3D
    ModeGraphique "1" *-- "1" Rendu3D : projette en 3D
    VueGrille2D ..> Grille : lit
    VueGrille2D ..> Motif : prévisualise
    Rendu3D ..> Grille3D : affiche
    ModeGraphique ..> FichierGrille : sauvegarde
    ModeGraphique "1" *-- "0..*" Motif : propose
    Tests ..> Jeu : vérifie
    Tests ..> TestsFichiers : appelle
    Tests ..> TestsExtensions : appelle
    TestsFichiers ..> FichierGrille : teste
    TestsFichiers ..> ModeConsole : teste
    TestsExtensions ..> Jeu : vérifie réinitialisation, stabilité, aléatoire, HighLife et tore
    TestsExtensions ..> Grille3D : vérifie Life 4555, tore 3D et stabilité
    TestsExtensions ..> Grille : vérifie tore, obstacles, hors bornes, aMemesEtats et copie
```

Notes de cohérence :

- `Jeu::regle_` est un pointeur non propriétaire `const Regle*` ; la règle active doit vivre au moins aussi longtemps que le `Jeu` (`ModeGraphique` stocke `regleConway_` et `regleHighLifeObj_` en attributs membres).
- `ModeGraphique` mémorise le budget initial. Une modification réussie (cellule, glisser, obstacle, motif ou bascule du tore) met la simulation en pause et, après la limite, efface `limiteAtteinte_` et fixe `nombreIterationsMaximum_` à `iteration + budgetInitial_`, sans remettre le compteur à zéro.
- `R` réinitialise en pause et restaure le tore et les obstacles initiaux ; Reset et Clear remettent `nombreIterationsMaximum_` à `budgetInitial_`. Clear conserve le tore courant.
- La grille est non torique par défaut (`Grille::torique_ = false`). En mode torique, chaque voisin sortant est replié modulo `lignes_` et `colonnes_`, horizontalement, verticalement et dans les coins ; le mode console ne l'active jamais.
- `T` ou le bouton `Tore` bascule le tore ; `O` ou le bouton `Outil obstacle` sélectionne l'outil Obstacle. Un clic avec cet outil inverse `Cellule::obstacle_` sans changer son état vivant ou mort ; le glisser ne s'applique pas aux obstacles.
- `Grille::evoluer` conserve exactement l'état d'un obstacle et n'appelle pas `Regle::doitEtreVivante` pour lui. `compterVoisinesVivantes` s'appuie sur `estVivante` : un obstacle vivant compte donc comme voisine, un obstacle mort non.
- `Jeu::reinitialiser` restaure `initiale_`, donc le tore et les obstacles définis à la construction. `Jeu::effacer` tue les cellules et retire les obstacles via `Grille::effacer`, sans modifier `torique_`.
- Le format texte 0/1 ne mémorise ni tore ni obstacles. `FichierGrille::lire` produit une grille non torique sans obstacle ; le mode console reste donc non torique et sans obstacle.
- Les obstacles vivants sont dessinés en bleu et les obstacles morts en gris acier ; les cellules normales vivantes sont vert émeraude et les mortes gris ardoise foncé. Une bordure cyan encadre la grille en mode torique, et le survol affiche un aperçu fantôme (émeraude si valide, rouge si hors limites) pour les motifs.
- `VueGrille2D::cellules_` est un `sf::VertexArray` de quads dont les positions centrées dans le canvas sont précalculées ; à chaque image, seules les couleurs des sommets sont mises à jour et la grille est dessinée en un seul appel `draw`. `ModeGraphique::dernierTitre_` mémorise le dernier titre SFML : la fenêtre n'est réécrite que lorsque le texte change.
- `TestsFichiers::executer` couvre les allers-retours (dont matrices non carrées), les formats valides CRLF et sans saut de ligne final, ainsi que les rejets : fichier vide, en-tête partiel, dimensions nulles ou négatives, données en trop, valeur texte ou flottante.
- `TestsExtensions.h` est inclus et `TestsExtensions::executer` est appelé par `Tests::executer` de façon inconditionnelle ; il vérifie le tore (repli 3x3, tore 2x2 et multiplicités modulo, obstacle de bord torique), les obstacles figés mais comptés, les accès aux obstacles hors bornes sans modification, Reset/Clear, la double bascule du tore, le contrat de `aMemesEtats`, la copie indépendante des cellules, une grande grille parallèle 200x200, la règle `RegleHighLife`, le changement dynamique de règle et la génération aléatoire `remplirAleatoire`.
- `Grille::evoluer` calcule la génération suivante en parallèle dès que la grille compte au moins 16 384 cellules et 16 lignes et que plusieurs cœurs sont disponibles, avec au plus 16 threads issus de `std::thread::hardware_concurrency`. Le tableau des états futurs est un `std::vector<unsigned char>` (et non `std::vector<bool>`) pour que chaque thread écrive une case mémoire distincte sans course de données. Les états courants ne sont modifiés qu'après le `join` de tous les threads. En dessous des seuils ou avec un seul cœur, le calcul reste séquentiel. `Regle::doitEtreVivante` peut donc être appelée concurremment : une implémentation doit être thread-safe et sans effet de bord.
- Le glisser gauche (ou droit pour effacer en mode Cellule) réutilise `etatGlisser_` et `Jeu::modifierCellule` ; les alertes et confirmations sont portées par `message_`.
- La répétition automatique du clavier est désactivée sur la fenêtre SFML.
- `Motif::predefinis` fournit Planeur 3x3, Clignotant 3x3, Bloc 2x2, Crapaud 2x4, Vaisseau (LWSS) 4x5 et Canon de Gosper 9x36 ; `Motif::pivoter` réalise une rotation horaire de 90°.
- Au lancement du mode graphique, `PopUpAccueil` affiche une fenêtre modale présentant l'histoire du Jeu de la vie, ses règles (2D et 3D) et les commandes ; elle peut être rouverte à tout moment via `H` ou le bouton `Règles (H)`. `PanneauControle` gère le panneau latéral indépendamment du modèle via sa structure `EtatAffichage`, et `StyleUi` (`StyleUi.h`/`.cpp`) factorise la palette et les fonctions de dessin communes.
- Le mode 3D (`V` ou `Vue 3D (V)`) s'appuie sur `Grille3D` (cube `12x12x12`, voisinage de Moore à 26 voisins, règle `Regle3D` Life 4555 `B5/S45`) et `Rendu3D` (projection perspective logicielle, algorithme du peintre et suppression des faces arrière) sans bibliothèque externe.
- `ModeConsole::executer` supprime au préalable, dans le dossier de sortie, uniquement les fichiers réguliers nommés exactement `iteration_<chiffres>.txt` ; les autres fichiers et dossiers sont conservés.

## Diagramme d'activité

```mermaid
flowchart TD
    A([Début]) --> B[Lire les paramètres et le fichier]
    B --> C{Entrée valide ?}
    C -- Non --> D[Afficher l'erreur]
    D --> Z([Fin])
    C -- Oui --> E[Créer la grille, les cellules et le jeu]
    E --> F{Mode choisi}
    F -- Console --> G[Créer le dossier, nettoyer les anciens iteration_N.txt ciblés et écrire l'itération 0]
    G --> I{Itérations restantes et grille non stable ?}
    I -- Non --> Z
    I -- Oui --> J[Compter les voisines et calculer tous les états futurs, en parallèle sur les grandes grilles]
    J --> K[Appliquer simultanément les états et détecter la stabilité]
    K --> M[Écrire la grille dans son fichier]
    M --> I

    F -- Graphique --> H[Ouvrir la fenêtre et créer la barre latérale]
    H --> N{Fenêtre ouverte ?}
    N -- Non --> Z
    N -- Oui --> O[Traiter lecture, pause, pas à pas, vitesse, reset en pause, bascule du tore et édition cellule/obstacle/glisser]
    O --> P{Édition cellule/obstacle, glisser, bascule du tore, reset, clear ou motif valide ?}
    P -- Modification valide --> Q[Appliquer, mettre en pause et ajuster le budget : prolongation après limite, budget initial après Reset/Clear]
    P -- Motif refusé --> W[Afficher Motif hors limites]
    P -- Aucune édition --> R{Lecture active, délai écoulé, non stable et limite non atteinte ?}
    Q --> R
    W --> R
    R -- Non --> V[Afficher la grille et l'interface]
    R -- Oui --> S[Calculer et appliquer une itération]
    S --> T{Stable ou limite atteinte ?}
    T -- Non --> V
    T -- Oui --> U[Mettre en pause sans fermer la fenêtre]
    U --> V
    V --> N
```

## Diagramme de séquence — une itération en mode console (sans tore ni obstacle)

```mermaid
sequenceDiagram
    actor Utilisateur
    participant Main
    participant Fichier as FichierGrille
    participant Grille
    participant Jeu
    participant Console as ModeConsole
    participant Cellule
    participant Etat as EtatCellule
    participant Regle as RegleConway

    Utilisateur->>Main: fichier, mode console, limite
    Main->>Fichier: lire(chemin)
    Fichier->>Grille: créer(dimensions, états)
    Grille->>Cellule: créer les cellules
    Fichier-->>Main: grille initiale
    Main->>Jeu: créer(grille, règle)
    Main->>Console: executer(jeu, chemin, limite)
    Console->>Console: supprimer les anciens iteration_N.txt ciblés
    Console->>Fichier: ecrire(itération 0)
    loop Tant que la limite n'est pas atteinte et que la grille évolue
        Console->>Jeu: iterer()
        Jeu->>Grille: evoluer(règle)
        loop Pour chaque cellule (plages de lignes en parallèle sur les grandes grilles)
            Grille->>Cellule: estVivante()
            Cellule->>Etat: estVivante()
            Etat-->>Cellule: état courant
            Cellule-->>Grille: état courant
            Grille->>Regle: doitEtreVivante(état, voisines)
            Regle-->>Grille: état futur
        end
        Grille->>Cellule: changerEtat(état futur)
        Grille-->>Jeu: stabilité
        Jeu-->>Console: itération effectuée
        Console->>Fichier: ecrire(grille, fichier d'itération)
    end
    Console-->>Utilisateur: dossier de résultats et cause de l'arrêt
```
