#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sauvegarde.h"

/* Ecrit la partie dans sauvegarde/<nom>.sav. Renvoie 1 si ca a marche, 0 sinon.
   Le fichier contient : le nom de la carte, le score, le serpent et le bonus. */
int sauvegarder_partie(Jeu *jeu, char *nom)
{
    char chemin[200];
    FILE *f;
    Maillon *m;

    if (nom[0] == '\0' || strchr(nom, '/') != NULL) {
        return 0;
    }
    snprintf(chemin, sizeof(chemin), "sauvegarde/%s.sav", nom);
    f = fopen(chemin, "w");
    if (f == NULL) {
        return 0;
    }
    fprintf(f, "%s\n%d\n", jeu->nom_carte, jeu->score);
    fprintf(f, "%d\n", taille_serpent(jeu->serpent));
    for (m = jeu->serpent; m != NULL; m = m->suivant) {
        fprintf(f, "%c %d %d\n", m->lettre, m->ligne, m->colonne);
    }
    fprintf(f, "%c %d %d %d\n", jeu->bonus_lettre, jeu->bonus_ligne, jeu->bonus_colonne, jeu->bonus_duree);
    fclose(f);
    return 1;
}

/* Relit une partie sauvegardee (la carte est relue depuis son fichier).
   Renvoie NULL si le fichier n'existe pas ou n'est pas valide. */
Jeu *charger_partie(char *nom)
{
    char chemin[200], carte[100];
    FILE *f;
    Jeu *jeu;
    int n, i, score;
    Maillon *m;
    char *lettres;
    int *lignes, *colonnes;

    if (nom[0] == '\0' || strchr(nom, '/') != NULL) {
        return NULL;
    }
    snprintf(chemin, sizeof(chemin), "sauvegarde/%s.sav", nom);
    f = fopen(chemin, "r");
    if (f == NULL) {
        return NULL;
    }
    if (fgets(carte, sizeof(carte), f) == NULL) {
        fclose(f);
        return NULL;
    }
    carte[strcspn(carte, "\n")] = '\0';
    if (fscanf(f, "%d %d", &score, &n) != 2 || n < 1 || n > 40000) {
        fclose(f);
        return NULL;
    }

    jeu = calloc(1, sizeof(Jeu));
    lettres = malloc(n * sizeof(char));
    lignes = malloc(n * sizeof(int));
    colonnes = malloc(n * sizeof(int));
    jeu->carte = lire_carte(carte);
    strcpy(jeu->nom_carte, carte);
    jeu->score = score;

    for (i = 0; i < n; i++) {
        if (fscanf(f, " %c %d %d", &lettres[i], &lignes[i], &colonnes[i]) != 3
            || lignes[i] < 0 || colonnes[i] < 0) {
            n = i;
            break;
        }
    }
    if (jeu->carte != NULL && n > 0) {
        /* on remet les maillons dans l'ordre en commencant par la queue */
        for (i = n - 1; i >= 0; i--) {
            jeu->serpent = ajouter_tete(jeu->serpent, lettres[i], lignes[i], colonnes[i]);
        }
        if (fscanf(f, " %c %d %d %d", &jeu->bonus_lettre, &jeu->bonus_ligne,
                   &jeu->bonus_colonne, &jeu->bonus_duree) != 4) {
            jeu->bonus_duree = 0;
        }
    }
    fclose(f);
    free(lettres);
    free(lignes);
    free(colonnes);

    /* verification : le serpent doit etre dans la carte, pas sur un obstacle */
    if (jeu->carte == NULL || jeu->serpent == NULL) {
        liberer_jeu(jeu);
        return NULL;
    }
    for (m = jeu->serpent; m != NULL; m = m->suivant) {
        if (m->ligne >= jeu->carte->lign || m->colonne >= jeu->carte->col
            || jeu->carte->elt[m->ligne][m->colonne] == '#') {
            liberer_jeu(jeu);
            return NULL;
        }
    }
    if (jeu->bonus_ligne < 0 || jeu->bonus_ligne >= jeu->carte->lign
        || jeu->bonus_colonne < 0 || jeu->bonus_colonne >= jeu->carte->col) {
        jeu->bonus_duree = 0;
    }
    return jeu;
}
