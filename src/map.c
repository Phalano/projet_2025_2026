#include "../header/map.h"
#include "../header/matrice.h"
#include <stdio.h>

// Source - https://stackoverflow.com/q/230062
// Posted by Dave Marshall, modified by community. See post 'Timeline' for change history
// Retrieved 2026-11-04, License - CC BY-SA 4.0
int exists(const char *fname)
{
    FILE *file;
    if ((file = fopen(fname, "r")))
    {
        fclose(file);
        return 1;
    }
    return 0;
}

//Verifie si la map dans le fichier map.txt est correcte

int map_correct(FILE* map){
    int i, j, lign, col;
    char o;
    fscanf(map, "%d %d", lign, col);
    for(i = 0; i < lign; i++){
        for(j = 0; j < col; j++){
            fscanf(map, "%c", &o);
            if(i == 0 || i == lign - 1){
                if(o != '#'){
                    return 0;
                }
            }
        }
        if(j == 0 || j == col - 1){
            if(0 != '#'){
                return 0;
            }
        }
    }
    fclose(map);
    return 1;
}


//Creer la map, et la sauvegarde dans le fichier map.txt dans le dossier bin, il le creer si il n'existe pas

int map_create(int col, int lign){
    int choix;
    if(exists("sauvegarde/map.txt") == 1){
        FILE* fp = fopen("sauvegarde/map.txt", "r");
        if(map_correct(fp) == 1){
            fclose(fp);
            return 1;
        }
        printf("La map n'est pas valide\nvoulez vous une nouvelle carte: \n1- oui     2-non\n");
        scanf("%d", &choix);
        if(choix != 1){
            return 0;
        }
    }
    // A refaire, logique pas bonne
    /*if(choix == 1){
        FILE* fp = fopen("sauvegarde/map.txt", "w");
    }
    matrice* m = matrice_create(col, lign);
    int i, j;
    matrice_null(m);
    for(i = 0;  i < m->lign; i++){
        matrice_set(m, 0, i, "#");
        matrice_set(m, m->lign - 1, i, "#");
    }
    for(j = 0; j < m->col; j++){
        matrice_set(m, j, 0, "#");
        matrice_set(m, j, m->col - 1, "#");
    }
    matrice_save(m, fp);
    fclose(fp);
    */
}
