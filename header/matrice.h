#ifndef MATRICE_H
#define MATRICE_H
#include <stdio.h>
#include <stdlib.h>

//definie la structure de donnees Matrice, pour gerer les coordonnees de la carte
typedef struct matrice_{ 
    int lign;
    int col;
    char **elt;
} matrice;

matrice* matrice_create(int col, int lign);
void matrice_free(matrice* r);
void matrice_null(matrice* r);
void matrice_set(matrice* m, int i, int j, char x);
char matrice_get(matrice* m, int i, int j);
void matrice_print(matrice* m);
matrice* matrice_file(FILE* fp);
void matrice_save(matrice* m, FILE* fp);

#endif
