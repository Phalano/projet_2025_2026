#ifndef JEU_H
#define JEU_H

#include "matrice.h"
#include "serpent.h"

#define DUREE_BONUS 10

typedef struct {
    matrice *carte;
    Maillon *serpent;
    char nom_carte[100];
    int score;
    char bonus_lettre;
    int bonus_ligne;
    int bonus_colonne;
    int bonus_duree;
} Jeu;

matrice *lire_carte(char *nom_fichier);
Jeu *creer_jeu(char *nom_carte);
int recommencer(Jeu *jeu);
void liberer_jeu(Jeu *jeu);
void afficher_jeu(Jeu *jeu);
int deplacer(Jeu *jeu, char touche);
int jouer(Jeu *jeu);
int lire_ligne(char *texte, int taille);

#endif
