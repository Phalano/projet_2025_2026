#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "jeu.h"

/* Lit une ligne au clavier (sans le retour a la ligne). Renvoie 0 a la fin du fichier */
int lire_ligne(char *texte, int taille){
    if (fgets(texte, taille, stdin) == NULL) {
        return 0;
    }

    texte[strcspn(texte, "\n")] = '\0';
    return 1;
}

/* Ouvre le fichier de la carte (tel quel, sinon dans le dossier sauvegarde)
   et la lit avec matrice_file. Renvoie NULL si ca ne marche pas. */
matrice *lire_carte(char *nom_fichier){
    char chemin[200];
    FILE *f;
    matrice *m;

    f = fopen(nom_fichier, "r");
    if (f == NULL){
        snprintf(chemin, sizeof(chemin), "sauvegarde/%s", nom_fichier);
        f = fopen(chemin, "r");
    }

    if (f == NULL){
        return NULL;
    }

    m = matrice_file(f);
    fclose(f);
    return m;
}

/* Fait apparaitre un bonus sur une case vide choisie au hasard */
static void nouveau_bonus(Jeu *jeu){
    int essai, ligne, colonne;

    for (essai = 0; essai < 1000; essai++) {
        ligne = rand() % jeu->carte->lign;
        colonne = rand() % jeu->carte->col;
        if (jeu->carte->elt[ligne][colonne] == ' '
            && lettre_en_position(jeu->serpent, ligne, colonne) == 0) {
            jeu->bonus_lettre = 'a' + rand() % 26;
            jeu->bonus_ligne = ligne;
            jeu->bonus_colonne = colonne;
            jeu->bonus_duree = DUREE_BONUS;
            return;
        }
    }
}

/* Remet la partie a zero : le serpent z est place sur la premiere case libre
   (en haut a gauche). Renvoie 0 si la carte n'a aucune case libre. */
int recommencer(Jeu *jeu)
{
    int i, j;

    liberer_serpent(jeu->serpent);
    jeu->serpent = NULL;
    for (i = 0; i < jeu->carte->lign; i++) {
        for (j = 0; j < jeu->carte->col; j++) {
            if (jeu->carte->elt[i][j] == ' ' && jeu->serpent == NULL) {
                jeu->serpent = creer_serpent(i, j);
            }
        }
    }
    if (jeu->serpent == NULL) {
        return 0;
    }
    jeu->score = 0;
    jeu->bonus_duree = 0;
    nouveau_bonus(jeu);
    return 1;
}

Jeu *creer_jeu(char *nom_carte)
{
    Jeu *jeu = calloc(1, sizeof(Jeu));

    if (jeu == NULL) {
        return NULL;
    }
    jeu->carte = lire_carte(nom_carte);
    if (jeu->carte == NULL) {
        free(jeu);
        return NULL;
    }
    strcpy(jeu->nom_carte, nom_carte);
    if (!recommencer(jeu)) {
        liberer_jeu(jeu);
        return NULL;
    }
    return jeu;
}

void liberer_jeu(Jeu *jeu)
{
    if (jeu == NULL) {
        return;
    }
    liberer_serpent(jeu->serpent);
    matrice_free(jeu->carte);
    free(jeu);
}

void afficher_jeu(Jeu *jeu)
{
    int i, j;
    char c;

    printf("\033[2J\033[H");
    printf("Score : %d   Taille : %d\n\n", jeu->score, taille_serpent(jeu->serpent));
    for (i = 0; i < jeu->carte->lign; i++) {
        for (j = 0; j < jeu->carte->col; j++) {
            c = jeu->carte->elt[i][j];
            if (lettre_en_position(jeu->serpent, i, j) != 0) {
                c = lettre_en_position(jeu->serpent, i, j);
            } else if (jeu->bonus_duree > 0 && jeu->bonus_ligne == i && jeu->bonus_colonne == j) {
                c = jeu->bonus_lettre;
            }
            printf("%c ", c);
        }
        printf("\n");
    }
    if (jeu->bonus_duree > 0) {
        printf("\nBonus : %c (encore %d deplacements)\n", jeu->bonus_lettre, jeu->bonus_duree);
    } else {
        printf("\nBonus : aucun\n");
    }
    printf("o = haut, k = gauche, m = droite, l = bas, q = quitter\n");
}

/* Deplace le serpent. Renvoie 0 si tout va bien, 1 si le joueur a perdu,
   2 si la touche ne correspond a aucune direction */
int deplacer(Jeu *jeu, char touche)
{
    int ligne = jeu->serpent->ligne;
    int colonne = jeu->serpent->colonne;
    char lettre;

    if (touche == 'o') {
        ligne--;
    } else if (touche == 'l') {
        ligne++;
    } else if (touche == 'k') {
        colonne--;
    } else if (touche == 'm') {
        colonne++;
    } else {
        return 2;
    }

    /* perdu : obstacle (ou en dehors de la carte) ou sur le serpent */
    if (matrice_get(jeu->carte, ligne, colonne) == '#') {
        return 1;
    }
    if (lettre_en_position(jeu->serpent, ligne, colonne) != 0) {
        return 1;
    }

    if (jeu->bonus_duree > 0 && jeu->bonus_ligne == ligne && jeu->bonus_colonne == colonne) {
        /* le bonus est mange : sa lettre devient la tete du serpent */
        lettre = jeu->bonus_lettre;
        jeu->serpent = ajouter_tete(jeu->serpent, lettre, ligne, colonne);
        if (lettre == 'a' || lettre == 'e' || lettre == 'i' || lettre == 'o' || lettre == 'u' || lettre == 'y') {
            jeu->score = jeu->score + 10;
        } else {
            jeu->score = jeu->score + 5;
        }
        jeu->bonus_duree = 0;
    } else {
        avancer_serpent(jeu->serpent, ligne, colonne);
        if (jeu->bonus_duree > 0) {
            jeu->bonus_duree--;
        }
    }

    /* s'il n'y a plus de bonus, un nouveau peut apparaitre */
    if (jeu->bonus_duree == 0 && rand() % 2 == 0) {
        nouveau_bonus(jeu);
    }
    return 0;
}

/* Boucle de jeu dans le terminal. Renvoie 1 si le joueur a perdu, 0 s'il a quitte */
int jouer(Jeu *jeu)
{
    char ligne[100];
    int i, resultat;

    afficher_jeu(jeu);
    while (lire_ligne(ligne, 100)) {
        for (i = 0; ligne[i] != '\0'; i++) {
            if (ligne[i] == 'q'){
                return 0;
            }

            resultat = deplacer(jeu, ligne[i]);
            if (resultat == 1){
                afficher_jeu(jeu);
                printf("\nPerdu !\n");
                return 1;
            }
            
            if (resultat == 0) {
                afficher_jeu(jeu);
            }
        }
    }
    return 0;
}
