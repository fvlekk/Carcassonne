# Carcassonne

Implémentation en C du jeu de plateau **Carcassonne** jouable dans le terminal. 2 à 6 joueurs posent des tuiles pour construire un paysage, placent des meeples et marquent des points.

```
  ___                                                   
 / __|__ _ _ _ __ __ _ ______ ___ _ _  _ _  ___        
| (__/ _` | '_/ _/ _` (_-<_-</ _ \ ' \| ' \/ -_)       
 \___\__,_|_| \__\__,_/__/__/\___/_||_|_||_\___|        
```

---

## Aperçu

Le jeu repose sur 72 tuiles représentant routes, cités, prairies et abbayes. Chaque joueur place une tuile à son tour, la fait correspondre aux tuiles adjacentes, et peut y poser un meeple pour revendiquer une feature et marquer des points lorsqu'elle est complétée.

---

## Fonctionnalités

- 2 à 6 joueurs en local (même terminal)
- 72 tuiles chargées depuis un fichier CSV (`data/tuiles_base_simplifiees.csv`)
- Rotation des tuiles (gauche / droite) avant placement
- Validation automatique des positions légales (correspondance des bords)
- Placement de meeples sur les features (route, cité, prairie, abbaye)
- Calcul des points en temps réel sur les features complétées
- Évaluation finale des features incomplètes
- Classement des joueurs en cours de partie (`C`)
- Affichage couleur ANSI, meeples colorés (6 couleurs)
- Interface entièrement en terminal (compatible Linux / macOS / WSL)

---

## Features des tuiles

| Symbole | Feature |
|---------|---------|
| `p` | Prairie (meadow) |
| `r` | Route (road) |
| `c` | Cité (city) |
| `b` | Blason (coat-of-arms) |
| `v` | Village |
| `a` | Abbaye (abbey) |

Chaque tuile a 5 côtés : 4 bords (Nord, Est, Sud, Ouest) + 1 centre.

---

## Règles de score

| Feature | Points (complétée) | Points (finale) |
|---------|-------------------|-----------------|
| Route | 1 par segment | 1 par segment |
| Cité | 2 par tuile | 1 par tuile |
| Blason | +2 par blason dans la cité | +1 par blason |
| Abbaye | 9 (entourée des 8 tuiles) | 1 + tuiles adjacentes |
| Village | 9 (entouré des 8 tuiles) | 1 + tuiles adjacentes |

---

## Commandes en jeu

| Touche | Action |
|--------|--------|
| `R` | Rotation droite de la tuile |
| `L` | Rotation gauche de la tuile |
| `Y` | Valider le placement |
| `P` | Ignorer la tuile et en piocher une autre |
| `C` | Afficher le classement en cours |
| `M` | Changer le mode d'affichage |
| `Q` | Quitter la partie |

---

## Architecture

```
Carcassonne/
├── main.c              # Point d'entrée — boucle principale du jeu
├── Makefile
├── data/
│   └── tuiles_base_simplifiees.csv   # 72 tuiles (5 colonnes : N, E, S, O, Centre)
├── include/
│   ├── GAME_STRUCTURES.h   # Structures principales (game, grid, tile, player...)
│   ├── tile.h
│   ├── grid.h
│   ├── player.h
│   ├── meeple.h
│   ├── points.h
│   ├── stack.h
│   └── game.h
└── src/
    ├── tile.c          # Affichage, rotation, correspondance de bords
    ├── grid.c          # Grille 143×143, placement et validation
    ├── player.c        # Initialisation et affichage des joueurs
    ├── meeple.c        # Placement et récupération des meeples
    ├── points.c        # Calcul des points, évaluation finale, classement
    ├── stack.c         # Pioche — chargement CSV, mélange, tirage
    └── game.c          # Initialisation de la partie
```

### Structures de données principales

```c
typedef struct tuile {
    int id;
    int x, y;
    side sides[5];   // 4 bords + 1 centre
} tile;

typedef struct grille {
    int nb_tiles;
    tile tab[143][143];   // Grille de jeu (centre à 72,72)
} grid;

typedef struct joueur {
    int id;
    int color;
    int nb_meeple;   // Max 7 par joueur
    int score;
} player;

typedef struct jeux {
    int nb_players;
    player players[7];
    stack deck;
    grid board;
} game;
```

---

## Prérequis

- GCC (version 7+)
- `make`
- Terminal avec support ANSI/couleurs (Linux, macOS, Windows Terminal + WSL)

---

## Compilation & Lancement

```bash
# Cloner le repo
git clone https://github.com/fvlekk/Carcassonne.git
cd Carcassonne

# Compiler
make

# Jouer
./main

# Nettoyer les fichiers compilés
make clean
```

---

## Déploiement & Distribution

Carcassonne est un jeu en console C — aucun serveur ni dépendance externe requis.

### Linux / macOS / WSL

```bash
git clone https://github.com/fvlekk/Carcassonne.git
cd Carcassonne
make
./main
```

Prérequis :
```bash
# Ubuntu / Debian
sudo apt install gcc make

# macOS
xcode-select --install
```

### Via Docker (sans gcc sur la machine)

```dockerfile
FROM gcc:latest
WORKDIR /app
COPY . .
RUN make
CMD ["./main"]
```

```bash
docker build -t carcassonne .
docker run -it carcassonne
```

> Le flag `-it` est obligatoire pour avoir un terminal interactif.

### Compatibilité

| Environnement | Compatible |
|---------------|------------|
| Linux natif | Oui |
| macOS | Oui |
| WSL2 (Windows) | Oui |
| Windows natif (MSVC) | Non (`termios.h` requis) |
| Docker | Oui |

---

## Licence

Ce projet est distribué sous licence [MIT](LICENSE).
