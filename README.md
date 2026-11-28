# Tetriste

Projet réalisé en février 2024 dans le cadre du cours de Programmation C de L2 Mathématiques-Informatique (MIDO) à l'Université Paris-Dauphine.

## Contributeurs

- **Niels Souffir** — Étudiant à l'ENSAE Paris.
- **Oren Elbaz** — Étudiant à CentraleSupélec.

## Présentation du projet

Tetriste est un jeu de réflexion dans lequel le joueur doit insérer des pièces de différentes formes et couleurs aux extrémités d'un plateau linéaire.

L'objectif est de former des alignements d'au moins trois pièces consécutives de même forme ou de même couleur afin de les faire disparaître et de maximiser son score.

Le projet repose sur l'utilisation de listes chaînées circulaires, simples et doubles, et propose deux interfaces :

- **TECONTENT** : interface dans le terminal en ASCII art.
- **TAVALIDE** : interface graphique réalisée avec SDL2.

## Fonctionnalités

- Génération aléatoire des pièces (4 formes et 4 couleurs).
- Insertion des pièces à gauche ou à droite du plateau.
- Décalage circulaire des pièces selon leur forme ou leur couleur.
- Suppressions en cascade et gestion du score.
- Affichage des prochaines pièces.
- Sauvegarde et chargement des parties.
- Classement des meilleurs joueurs.
- Personnalisation des paramètres du jeu.

## Installation et utilisation

Toutes les commandes doivent être exécutées depuis la racine du projet.

### Prérequis

Un compilateur C et `make` sont nécessaires.

Pour l'interface graphique, il faut également installer les bibliothèques SDL2, SDL2_ttf et SDL2_image.

**macOS (avec Homebrew)**

```bash
brew install sdl2 sdl2_ttf sdl2_image
```

**Linux (Ubuntu/Debian)**

```bash
sudo apt install build-essential libsdl2-dev libsdl2-ttf-dev libsdl2-image-dev
```

### Version graphique (TAVALIDE)

Pour compiler et lancer le jeu :

```bash
make sdl
./tetriste
```

L'utilisation de Valgrind est déconseillée pour cette version, car elle ralentit considérablement l'exécution du jeu.

### Version terminal (TECONTENT)

Pour compiler et lancer le jeu :

```bash
make ascii
./tetriste
```

Cette version ne nécessite aucune bibliothèque SDL.

Le Makefile sélectionne automatiquement la macro correspondant à l'interface choisie (`TAVALIDE` ou `TECONTENT`). Aucune modification manuelle du code source n'est nécessaire pour changer d'interface.

### Nettoyage

Pour supprimer les fichiers générés lors de la compilation :

```bash
make clean
```

## Comment jouer ?

Le joueur dispose de quatre formes (carré, losange, rond et triangle) et de quatre couleurs (bleu, jaune, rouge et vert).

À chaque tour, il peut insérer la prochaine pièce à gauche ou à droite du plateau, ou effectuer une rotation des pièces déjà présentes.

### Interface graphique (SDL2)

| Commande | Action |
|---|---|
| ← | Insérer la prochaine pièce à gauche du plateau. |
| → | Insérer la prochaine pièce à droite du plateau. |
| Échap | Mettre le jeu en pause. |
| Clic sur une couleur | Effectuer une rotation par couleur. |
| Clic sur une forme | Effectuer une rotation par forme. |

La navigation dans les menus s'effectue à l'aide de la souris.

### Interface terminal (ASCII art)

Les différentes actions possibles sont affichées et numérotées dans le terminal.

Pour effectuer une action (insertion, rotation, pause, sauvegarde, etc.), il suffit de saisir le numéro correspondant, puis d'appuyer sur Entrée.

### Rotations des pièces

En plus des insertions, le joueur peut effectuer des décalages circulaires vers la gauche :

- **Rotation par couleur** : les formes des pièces d'une même couleur sont décalées circulairement, tandis que leurs couleurs restent inchangées.
- **Rotation par forme** : les couleurs des pièces d'une même forme sont décalées circulairement, tandis que leurs formes restent inchangées.

Ces rotations permettent de créer de nouveaux alignements sans ajouter de pièce au plateau.

Dans la version graphique, il suffit de cliquer sur la forme ou la couleur souhaitée. Dans la version ASCII, il faut saisir le numéro de l'action correspondante, puis appuyer sur Entrée.

### Score et fin de partie

Chaque suppression de pièces rapporte des points. Les suppressions obtenues grâce aux rotations et les suppressions en cascade permettent d'obtenir des points supplémentaires.

La partie se termine lorsque le nombre de pièces sur le plateau dépasse la limite autorisée.

Le joueur doit donc anticiper ses insertions et ses rotations afin de limiter le nombre de pièces présentes sur le plateau et de maximiser son score.

Le menu de pause permet notamment de sauvegarder la partie pour la reprendre ultérieurement.

## Personnalisation du jeu

Plusieurs paramètres peuvent être modifiés directement dans le fichier `header.h` :

| Macro | Description |
|---|---|
| `MAX_BEST_PLAYERS` | Nombre maximal de joueurs dans le classement. |
| `MAX_PIECES_ON_GAMEBOARD` | Nombre maximal de pièces sur le plateau. |
| `MAX_PIECE_TO_DISPLAY` | Nombre de prochaines pièces affichées. |

Après modification, il suffit de recompiler le programme.

Ces paramètres sont détaillés dans le rapport technique `dev.pdf`.

## Aperçu du jeu

### Menu principal

| Version graphique | Version ASCII |
| :---: | :---: |
| ![](screenshots/menu_principal.png) | ![](screenshots/menu_principal_ascii.png) |

### Plateau de jeu

| Version graphique | Version ASCII |
| :---: | :---: |
| ![](screenshots/plateau_jeu.png) | ![](screenshots/plateau_jeu_ascii.png) |

### Menu de pause

| Version graphique | Version ASCII |
| :---: | :---: |
| ![](screenshots/menu_pause.png) | ![](screenshots/menu_pause_ascii.png) |

### Classement des joueurs

| Version graphique | Version ASCII |
| :---: | :---: |
| ![](screenshots/top_joueur.png) | ![](screenshots/top_joueur_ascii.png) |

### Sauvegarde et fin de partie

| Sauvegarde | Game Over |
| :---: | :---: |
| ![](screenshots/sauvegarde.png) | ![](screenshots/game_over.png) |

## Documentation

- [Sujet du projet](description_projet.pdf) : description du jeu, règles et fonctionnalités attendues.
- [Rapport technique](dev.pdf) : structures de données, choix algorithmiques, complexité des opérations, gestion de la mémoire et répartition du travail.

## Structure du projet

```text
Tetriste/
├── main.c                  # Programme principal
├── fichier.c               # Implémentation des fonctions du jeu
├── header.h                # Structures, macros et prototypes
├── Makefile                # Compilation des deux interfaces
│
├── fonts/                  # Polices de l'interface graphique
├── shapes_colors/          # Ressources graphiques des pièces
├── screenshots/            # Captures d'écran du jeu
│
├── List_save_game          # Liste des parties sauvegardées
├── TopPlayer               # Classement des joueurs
│
├── description_projet.pdf  # Sujet original du projet
├── dev.pdf                 # Rapport technique
├── README.md
└── .gitignore
```
