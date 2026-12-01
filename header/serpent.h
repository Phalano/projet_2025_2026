#ifndef SERPENT_H
#define SERPENT_H

/* Le serpent est une liste chainee : le premier maillon est la tete */
typedef struct Maillon {
    char lettre;
    int ligne;
    int colonne;
    struct Maillon *suivant;
} Maillon;

Maillon *creer_serpent(int ligne, int colonne);
Maillon *ajouter_tete(Maillon *tete, char lettre, int ligne, int colonne);
void avancer_serpent(Maillon *tete, int ligne, int colonne);
char lettre_en_position(Maillon *tete, int ligne, int colonne);
int taille_serpent(Maillon *tete);
void liberer_serpent(Maillon *tete);

#endif
