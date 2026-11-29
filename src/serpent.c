#include <stdlib.h>
#include "serpent.h"

/* Serpent d'un seul maillon : la lettre z */
Maillon *creer_serpent(int ligne, int colonne)
{
    return ajouter_tete(NULL, 'z', ligne, colonne);
}

/* Ajoute un maillon devant la liste et renvoie la nouvelle tete */
Maillon *ajouter_tete(Maillon *tete, char lettre, int ligne, int colonne)
{
    Maillon *nouveau = malloc(sizeof(Maillon));

    if (nouveau == NULL) {
        return tete;
    }
    nouveau->lettre = lettre;
    nouveau->ligne = ligne;
    nouveau->colonne = colonne;
    nouveau->suivant = tete;
    return nouveau;
}

/* Fait avancer le serpent : la tete va sur la nouvelle case et chaque
   maillon prend l'ancienne place du precedent */
void avancer_serpent(Maillon *tete, int ligne, int colonne)
{
    Maillon *m;
    int ancienne_ligne, ancienne_colonne;

    for (m = tete; m != NULL; m = m->suivant) {
        ancienne_ligne = m->ligne;
        ancienne_colonne = m->colonne;
        m->ligne = ligne;
        m->colonne = colonne;
        ligne = ancienne_ligne;
        colonne = ancienne_colonne;
    }
}

/* Renvoie la lettre du serpent sur cette case, ou 0 s'il n'y en a pas */
char lettre_en_position(Maillon *tete, int ligne, int colonne)
{
    Maillon *m;

    for (m = tete; m != NULL; m = m->suivant) {
        if (m->ligne == ligne && m->colonne == colonne) {
            return m->lettre;
        }
    }
    return 0;
}

int taille_serpent(Maillon *tete)
{
    int n = 0;

    while (tete != NULL) {
        n++;
        tete = tete->suivant;
    }
    return n;
}

void liberer_serpent(Maillon *tete)
{
    Maillon *suivant;

    while (tete != NULL) {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}
