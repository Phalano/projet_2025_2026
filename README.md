# Projet Snake — Programmation Avancée (C)

Émulateur du jeu **Snake** en langage C dans un terminal, réalisé dans le cadre du module de **Programmation Avancée (Programmation 3)**.

---

## Équipe & Répartition du travail

* **Matthys** : Affichage dans le terminal, système de menus et initiation de l'étape 1 (gestion de la carte).
* **Dyclane** : Structure et évolution du serpent (liste chaînée, taille dynamique).
* **Philéas** : Gestion de la matrice dynamique (carte) et logique de déplacement.

---

## Présentation du jeu

Le joueur dirige un serpent représenté par une succession de lettres minuscules (`a`–`z`, initialement `z` en haut à gauche) à travers une carte délimitée par des murs (`#`).  
Des bonus alphabétiques apparaissent aléatoirement sur la carte : les manger fait grandir le serpent (la lettre du bonus devient la nouvelle tête) et augmente le score. La partie se termine si le serpent heurte un obstacle (`#`), sort de la carte ou se mord la queue.

---

## État d'avancement des étapes

- [x] **Étape 1 — Carte (`matrice.c` / `matrice.h`)** : Chargement d'une carte depuis un fichier texte (`lignes colonnes` puis grille de `#` et d'espaces) dans une matrice dynamique allouée en mémoire, et affichage dans la console.
- [x] **Étape 2 — Déplacement du serpent (`serpent.c`, `jeu.c`)** : Déplacement case par case avec rafraîchissement de l'écran et détection des collisions (murs, bords, corps du serpent).
- [x] **Étape 3 — Apparition et disparition des bonus (`jeu.c`)** : Génération aléatoire de lettres minuscules sur des cases libres avec une durée de vie limitée (`DUREE_BONUS` déplacements).
- [x] **Étape 4 — Évolution du serpent (`serpent.c`)** : Implémentation du serpent sous forme de **liste chaînée** ; chaque bonus mangé est ajouté en tête et allonge le serpent.
- [x] **Étape 5 — Gestion du score (`jeu.c`)** : Calcul et affichage en temps réel du score et de la taille du serpent (**+10 points** pour une voyelle `a, e, i, o, u, y`, **+5 points** pour une consonne).
- [x] **Étape 6 — Menu et sauvegarde (`menu.c`, `sauvegarde.c`)** :
  * Au lancement : démarrer une nouvelle partie en choisissant un fichier carte (`.txt`) ou charger une partie sauvegardée.
  * En cours de partie (`q`) : sauvegarder la partie en cours, recommencer à zéro sur la même carte, charger une nouvelle carte ou quitter le jeu.
- [ ] **Étape 7 — Interface graphique (SDL)** *(optionnel / extension)*.

---

## Architecture du projet

```text
projet_2025_2026/
├── Makefile          # Règles de compilation et de nettoyage
├── README.md         # Documentation du projet
├── header/           # Fichiers d'en-tête (.h)
│   ├── matrice.h
│   ├── serpent.h
│   ├── jeu.h
│   ├── menu.h
│   └── sauvegarde.h
├── src/              # Fichiers sources (.c)
│   ├── main.c        # Point d'entrée du programme
│   ├── matrice.c     # Allocation, lecture, affichage et sauvegarde de la carte
│   ├── serpent.c     # Liste chaînée du serpent (création, déplacement, croissance)
│   ├── jeu.c         # Boucle de jeu, bonus, score et détection des collisions
│   ├── menu.c        # Navigation dans les menus principal et pause
│   └── sauvegarde.c  # Sauvegarde et chargement d'une partie
├── sauvegarde/       # Dossier contenant les cartes et parties sauvegardées
├── obj/              # Fichiers objets générés (.o)
└── bin/              # Exécutable final (bin/snake)
```

---

## Choix des structures de données

1. **Matrice dynamique (`matrice`)** : Tableau 2D de caractères (`char **elt`) alloué dynamiquement selon les dimensions lues en en-tête du fichier carte. Permet de gérer des cartes de tailles variables (jusqu'à $200 \times 200$) et de libérer proprement la mémoire (`matrice_free`).
2. **Liste chaînée (`Serpent`)** : Chaque maillon stocke une lettre (`char`), ses coordonnées `(ligne, colonne)` et un pointeur vers le segment suivant. Ce choix permet une insertion en tête en temps constant $O(1)$ lorsqu'un bonus est mangé (`ajouter_tete`) ainsi qu'une croissance illimitée sans réallocation de tableau.
3. **Structure centrale (`Jeu`)** : Regroupe l'état complet d'une session (pointeur vers la `matrice`, pointeur vers le `Serpent`, score, nom de la carte et état du bonus actif) afin de simplifier la sauvegarde et la réinitialisation (`recommencer`).

---

## Compilation et exécution

### Prérequis
* Compilateur `gcc`
* Utilitaire `make`
* Terminal compatible avec les séquences ANSI (`\033[2J\033[H`)

### Commandes

```bash
# Compiler le projet (génère bin/snake)
make

# Lancer le jeu
./bin/snake

# Nettoyer les fichiers objets et l'exécutable
make clean
```

---

## Commandes en jeu

| Touche | Action |
| :---: | :--- |
| **`o`** | Déplacer vers le haut |
| **`l`** | Déplacer vers le bas |
| **`k`** | Déplacer vers la gauche |
| **`m`** | Déplacer vers la droite |
| **`q`** | Quitter la partie (ouvre le menu de pause / sauvegarde) |

*(Astuce : il est possible de saisir plusieurs directions à la suite sur une même ligne, par exemple `mmll`, avant d'appuyer sur Entrée.)*

---

## Format d'un fichier carte (`.txt`)

La première ligne indique le **nombre de lignes** suivi du **nombre de colonnes**, puis la grille est décrite ligne par ligne (`#` pour un obstacle, espace pour une case libre) :

```text
7 5
#####
#   #
# # #
# # #
#   #
#   #
#####
```