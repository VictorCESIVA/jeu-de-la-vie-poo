# Jeu de la vie

![CI](https://github.com/VictorCESIVA/jeu-de-la-vie-poo/actions/workflows/ci.yml/badge.svg)

Implémentation C++17 du jeu de la vie de John Conway, avec un mode console et un mode graphique SFML.

![Aperçu du mode graphique 2D](docs/capture.png)

![Aperçu du mode 3D](docs/capture_3d.png)

## Fonctionnalités

- Fenêtre d'accueil au lancement résumant l'histoire, l'intérêt et les règles du Jeu de la vie (rouvrable avec `H`).
- Modes console (écriture des itérations dans `<entrée>_out`) et graphique SFML interactif.
- Mode de jeu **3D** (`V`) sur un cube `12 x 12 x 12` avec la règle **Life 4555** (`B5 / S45`), rotation à la souris, zoom à la molette et rendu perspective temps réel.
- Grille torique (2D et 3D), cellules obstacles, génération aléatoire et sauvegarde vers `sauvegarde.txt`.
- Six motifs prédéfinis plaçables avec aperçu au survol et rotation à 90° (`Planeur`, `Clignotant`, `Bloc`, `Crapaud`, `Vaisseau`, `Canon`).
- Trois implémentations polymorphes de `Regle` : `RegleConway` (B3/S23), `RegleHighLife` (B36/S23) et `Regle3D` (B5/S45).
- Calcul parallèle de la génération suivante sur les grandes grilles 2D.
- Tests unitaires intégrés, exécutés par `make test`.

## Environnement et compilation

Récupérer le dépôt :

```bash
git clone https://github.com/VictorCESIVA/jeu-de-la-vie-poo.git
cd jeu-de-la-vie-poo
```

Sous Ubuntu 24.04, installer les outils nécessaires :

```bash
sudo apt-get install g++ make libsfml-dev fonts-dejavu-core
```

La police système **DejaVu Sans** est nécessaire au mode graphique ; elle est fournie par le paquet `fonts-dejavu-core`.

Puis, depuis ce dossier :

```bash
make
```

L'exécutable produit est `jeu_de_la_vie`. `./jeu_de_la_vie --help` affiche les options.

Sans `sudo`, SFML peut être installé dans un préfixe local et fourni au `Makefile` :

```bash
make PREFIX=$HOME/.local/opt/sfml-2.6
```

Le binaire embarque alors le chemin de recherche des bibliothèques (`-rpath`) et se lance sans `LD_LIBRARY_PATH`.

## Fichier d'entrée

La première ligne contient le nombre de lignes puis le nombre de colonnes. Les lignes suivantes contiennent uniquement des `0` (mort) et des `1` (vivant). Le fichier `grilles/exemple.txt` reprend l'exemple du sujet, et `grilles/demo.txt` fournit une grille `35 x 55` prête pour la démonstration graphique avec un canon à planeurs de Gosper. Ce format ne mémorise que les états : le mode torique et les obstacles sont des réglages de session qui ne sont pas enregistrés ; un nouveau lancement à partir d'un fichier repart d'une grille non torique et sans obstacle.

## Mode console

```bash
./jeu_de_la_vie grilles/exemple.txt console 10
```

Le dernier argument est le nombre maximal d'itérations ; il vaut 100 par défaut. Les fichiers `iteration_0.txt`, `iteration_1.txt`, etc. sont écrits dans `exemple.txt_out`, dans le dossier courant. L'itération 0 conserve l'état initial. Avant d'écrire un nouveau run, le mode console supprime uniquement les fichiers nommés exactement `iteration_<chiffres>.txt` (par exemple `iteration_3.txt`) dans ce dossier ; les autres fichiers et dossiers sont conservés. Le programme s'arrête dès qu'une itération ne modifie plus aucune cellule, même si la limite n'est pas atteinte. Le mode console reste non torique et sans obstacle.

## Mode graphique

```bash
./jeu_de_la_vie grilles/demo.txt graphique 80 1000
```

Les arguments sont le délai initial entre deux itérations en millisecondes et le nombre maximal d'itérations. Leurs valeurs par défaut sont 100 ms et 1000 itérations. Le délai initial doit être au moins 10 ms ; une valeur inférieure est refusée au lancement. Les raccourcis `+` et `-` bornent ensuite le délai entre 10 et 2000 ms.

Le panneau latéral regroupe les contrôles par sections (`Simulation`, `Grille`, `Outils`, `Motifs`, `Légende`) et affiche une carte de statistiques (itération, cellules vivantes, délai, dimensions) :

| Action | Raccourci |
|---|---|
| Basculer entre la vue 2D et la vue 3D | `V` |
| Afficher / fermer la fenêtre Histoire & Règles | `H` |
| Lecture / Pause | `Espace` |
| Pas à pas | `N` ou `flèche droite` |
| Vitesse `-` / `+` | `-` / `+` |
| Réinitialiser la grille initiale (ou le cube 3D) | `R` |
| Effacer toutes les cellules et retirer les obstacles | `C` |
| Remplir aléatoirement les cellules | `A` |
| Sauvegarder la grille 2D courante dans `sauvegarde.txt` | `S` |
| Basculer la grille torique (2D et 3D) | `T` |
| Basculer la règle 2D (`Conway` / `HighLife`) | `B` |
| Sélectionner l'outil Cellule (2D) | `0` |
| Sélectionner l'outil Obstacle (2D) | `O` |
| Sélectionner Planeur / Clignotant / Bloc / Crapaud / Vaisseau / Canon | `1` / `2` / `3` / `4` / `5` / `6` |
| Pivoter le motif (2D) ou basculer la rotation auto (3D) | `E` (ou clic droit en 2D) |
| Afficher / masquer le quadrillage (2D) | `G` |

En **mode 3D** (`V`), un cube `12 x 12 x 12` évolue selon la règle canonique de Carter Bays (**Life 4555**, `B5 / S45`) : une cellule survit avec 4 ou 5 voisines (sur 26) et naît avec 5 voisines. Maintenez le clic gauche sur la scène 3D et glissez pour orienter la caméra, utilisez la molette pour zoomer, et appuyez sur `E` (ou le bouton `Rot. auto`) pour activer ou couper la rotation automatique.

`+` réduit le délai de 50 ms (minimum 10 ms) et `-` l'augmente de 50 ms (maximum 2000 ms). Avec l'outil **Cellule**, un clic gauche sur une case inverse son état et mémorise le nouvel état pour le glisser ; un clic droit (ou glisser droit) efface rapidement les cellules. Avec un motif sélectionné, le survol de la grille affiche un aperçu fantôme (émeraude si valide, rouge si hors limites) et un clic droit pivote le motif de 90° ; un clic gauche le place centré sur la case, ou affiche `Motif hors limites` s'il déborde. Ce message est effacé par la prochaine action réussie, un changement d'outil, un reset ou un clear. Toute édition met la simulation en pause.

La grille est **non torique par défaut**. Le bouton `Tore : Non (T)` / `Tore : Oui (T)` ou la touche `T` bascule le tore (signalé par un cadre cyan autour de la grille) : chaque voisin sortant est alors replié modulo le nombre de lignes et de colonnes, horizontalement, verticalement et dans les coins. Avec l'outil **Obstacle** (`Obstacle (O)` ou `O`), un clic gauche inverse le drapeau d'obstacle de la case sans modifier son état vivant ou mort ; cet outil ne se glisse pas. Pendant `evoluer`, un obstacle est figé : il garde exactement son état et la règle n'est pas appelée pour lui. Un obstacle vivant compte néanmoins comme une voisine vivante pour les autres cellules ; un obstacle mort ne compte pas.

Lorsque la limite d'itérations est atteinte, une modification réussie (cellule, glisser, obstacle, motif, règle ou bascule du tore) met la simulation en pause, efface l'état de limite et accorde un nouveau budget d'itérations égal au budget initial, à partir de l'itération courante ; le compteur d'itérations n'est pas remis à zéro. Reset, Clear et Aléatoire restaurent le budget initial. Reset restaure en outre le tore et les obstacles initiaux, c'est-à-dire tels qu'ils étaient à la construction du Jeu, tandis que Clear tue toutes les cellules et retire les obstacles sans changer le tore courant. La répétition automatique des touches est désactivée : maintenir une touche ne la répète pas. `R` restaure aussi la grille initiale en pause ; le lancement du mode graphique reste automatique.

Les cellules normales vivantes sont vert émeraude et les mortes gris ardoise foncé ; les obstacles vivants sont bleus et les obstacles morts gris acier. L'état, l'itération, le nombre de cellules vivantes, le délai, les dimensions et les messages sont affichés dans le panneau latéral. Lorsque la grille devient stable ou que la limite d'itérations est atteinte, la simulation se met en pause mais la fenêtre reste ouverte. Fermer la fenêtre quitte le programme.

## Parallélisation

`Grille::evoluer` calcule la génération suivante en parallèle dès que la grille compte au moins 16 384 cellules et 16 lignes et que plusieurs cœurs sont disponibles, avec au plus 16 threads (`std::thread::hardware_concurrency`). En dessous de ces seuils ou avec un seul cœur, le calcul reste séquentiel pour éviter le coût de création des threads. Chaque thread traite une plage de lignes et écrit dans des indices distincts du tableau des états futurs ; les états courants ne sont modifiés qu'après la fin de tous les threads. Une implémentation de `Regle` doit donc être thread-safe et sans effet de bord.

## Tests unitaires intégrés

```bash
make test
```

Ou directement :

```bash
./jeu_de_la_vie --test
```

`Tests::verifierGrille` reçoit une grille initiale, une grille attendue et un nombre arbitraire d'itérations ; il s'arrête dès que la stabilité est détectée. Les scénarios métier vérifient un clignotant après une et deux itérations, ainsi que le scénario `le bloc reste stable lors d'une demande de cinq itérations`. Les tests de fichiers et de console sont regroupés dans `TestsFichiers::executer`, appelé par `Tests::executer` : ils couvrent les allers-retours lecture/écriture (dont matrices non carrées), les formats valides en CRLF ou sans saut de ligne final, le mode console, le nettoyage ciblé des anciens `iteration_N.txt` et la préservation des autres fichiers, ainsi que les rejets motivés : fichier vide, en-tête partiel, dimensions nulles ou négatives, données en trop, valeur texte ou flottante. `TestsExtensions` est intégré de façon inconditionnelle : son en-tête est inclus, son fichier source est compilé par le `Makefile` et `TestsExtensions::executer` est appelé par `Tests::executer` ; il couvre le repli torique horizontal, vertical et de coin, le tore 2x2 avec ses multiplicités modulo, les petites grilles 1x1 et 1xN, les obstacles figés mais comptés comme voisines, l'obstacle de bord torique, les accès aux obstacles hors bornes sans modification, la bascule d'obstacle et du tore, l'effacement, la réinitialisation, le contrat de `aMemesEtats`, la copie indépendante des états et obstacles, ainsi qu'un planeur sur une grille 200x200 qui exerce le chemin des grandes grilles (parallèle si plusieurs cœurs sont disponibles). Le programme renvoie 0 si tous les tests réussissent, sinon 1.

## Organisation du code

Le dépôt est organisé en quatre dossiers : `include/` (tous les fichiers d'en-tête `.h`), `src/` (les fichiers sources `.cpp` de l'application), `tests/` (les suites de tests unitaires) et `grilles/` (les grilles d'exemple `exemple.txt` et `demo.txt`).

- `Jeu` contrôle les itérations, détecte la stabilité et gère les éditions, le tore, les obstacles, l'effacement et la réinitialisation.
- `Grille` compte les voisines (avec repli torique optionnel), applique simultanément les nouveaux états, gère les obstacles et parallélise le calcul des grandes générations.
- `Cellule` possède un `EtatCellule` polymorphe (`EtatVivant` ou `EtatMort`) et un drapeau d'obstacle copié avec la cellule.
- `Motif` représente une forme rectangulaire, permet sa rotation à 90° (`pivoter`) et fournit les six motifs prédéfinis.
- `RegleConway`, `RegleHighLife` et `Regle3D` appliquent leurs règles respectives via l'interface abstraite `Regle`, indépendante des états.
- `Grille3D` et `Rendu3D` gèrent la simulation volumique `12 x 12 x 12` et sa projection 3D en SFML pur.
- `FichierGrille` isole la lecture et l'écriture des fichiers ; le format texte ne contient que les états 0/1.
- `ModeConsole` et `ModeGraphique` utilisent le modèle sans modifier ses règles ; l'interface SFML est découpée en composants dédiés (`VueGrille2D` pour le rendu 2D et l'aperçu au survol, `PanneauControle` pour le panneau latéral, `PopUpAccueil` pour la fenêtre d'aide et `StyleUi.h` pour les utilitaires graphiques communs).
- `Tests` vérifie le modèle et appelle `TestsFichiers`, qui isole les tests de fichiers et de mode console, ainsi que `TestsExtensions`.
- `TestsExtensions` vérifie le tore, les obstacles, leur réinitialisation, la copie indépendante des cellules et une grande grille parallèle.

Les diagrammes demandés se trouvent dans [CONCEPTION.md](CONCEPTION.md). Les quatre extensions bonus du sujet — grille torique, obstacles, motifs et parallélisation — sont implémentées.

## Licence

Distribué sous licence MIT. Voir [LICENSE](LICENSE).
