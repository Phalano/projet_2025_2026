#include <stdio.h>
#include <stdlib.h>
#include "menu.h"
#include "sauvegarde.h"

/* Lit le choix du joueur. Renvoie -1 si on arrive a la fin du fichier */
static int lire_choix(void)
{
    char texte[100];

    printf("Votre choix : ");
    if (!lire_ligne(texte, 100)) {
        return -1;
    }
    return atoi(texte);
}

/* Demande le nom d'une carte et cree la partie (NULL si impossible) */
static Jeu *demander_carte(void){
    char nom[100];
    Jeu *jeu;

    printf("Nom du fichier de la carte (vide pour annuler) : ");
    if (!lire_ligne(nom, 100) || nom[0] == '\0') {
        return NULL;
    }
    jeu = creer_jeu(nom);
    if (jeu == NULL) {
        printf("Impossible de lire la carte %s\n", nom);
    }
    return jeu;
}

/* Menu du lancement du jeu. Renvoie NULL si le joueur quitte. */
Jeu *menu_depart(void)
{
    int choix;
    char nom[100];
    Jeu *jeu;

    while (1) {
        printf("=================\n");
        printf("===== SNAKE =====\n");
        printf("=================\n");
        printf("1 - Nouvelle partie\n");
        printf("2 - Charger une partie sauvegardee\n");
        printf("3 - Quitter\n");

        choix = lire_choix();
        if (choix == 1) {
            jeu = demander_carte();
            if (jeu != NULL) {
                return jeu;
            }
        } else if (choix == 2) {
            printf("Nom de la sauvegarde (vide pour annuler) : ");
            if (!lire_ligne(nom, 100)) {
                return NULL;
            }
            if (nom[0] != '\0') {
                jeu = charger_partie(nom);
                if (jeu != NULL) {
                    return jeu;
                }
                printf("Impossible de charger la sauvegarde %s\n", nom);
            }
        } else if (choix == 3 || choix == -1) {
            return NULL;
        } else {
            printf("Choix invalide\n");
        }
    }
}

/* Menu affiche quand le joueur quitte la partie ou perd.
   Renvoie 1 pour continuer a jouer, 0 pour quitter le jeu. */
int menu_fin(Jeu **jeu, int perdu)
{
    int choix;
    char nom[100];
    Jeu *nouveau;

    while (1) {
        printf("\n===== %s =====\n", perdu ? "PERDU" : "PARTIE ARRETEE");
        printf("Score : %d\n", (*jeu)->score);
        printf("1 - Sauvegarder la partie\n");
        printf("2 - Recommencer la partie\n");
        printf("3 - Charger une nouvelle carte\n");
        printf("4 - Quitter le jeu\n");
        choix = lire_choix();
        if (choix == 1) {
            if (perdu) {
                printf("On ne peut pas sauvegarder une partie perdue\n");
            } else {
                printf("Nom de la sauvegarde : ");
                if (!lire_ligne(nom, 100)) {
                    return 0;
                }
                if (sauvegarder_partie(*jeu, nom)) {
                    printf("Partie sauvegardee\n");
                } else {
                    printf("Erreur : sauvegarde impossible\n");
                }
            }
        } else if (choix == 2) {
            if (recommencer(*jeu)) {
                return 1;
            }
        } else if (choix == 3) {
            nouveau = demander_carte();
            if (nouveau != NULL) {
                liberer_jeu(*jeu);
                *jeu = nouveau;
                return 1;
            }
        } else if (choix == 4 || choix == -1) {
            return 0;
        } else {
            printf("Choix invalide\n");
        }
    }
}
