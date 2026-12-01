#include "../header/matrice.h"
#include <stdio.h>
#include <stdlib.h>

matrice* matrice_create(int col, int lign){
    int i;
    matrice* r = (matrice *) malloc(sizeof(matrice));
    r->lign = lign;
    r->col = col;
    r->elt = (char **) malloc(lign * sizeof(char *));
    for(i = 0; i < lign; i++){
        r->elt[i] = (char*) malloc(col * sizeof(char));
    }
    matrice_null(r);
    return r;
}

void matrice_free(matrice* r){
    int i;
    for(i = 0; i < r->lign; i++){
        free(r->elt[i]);
    }
    free(r->elt);
    free(r);
}

//met une case vide (un espace) partout
void matrice_null(matrice* r){
    int i, j;
    for(i = 0; i < r->lign; i++){
        for(j = 0; j < r->col; j++){
            r->elt[i][j] = ' ';
        }
    }
}

void matrice_set(matrice* m, int i, int j, char x){ //fonction pour modifier une valeur, i = ligne, j = colonne
    if(i >= 0 && i < m->lign && j >= 0 && j < m->col){
        m->elt[i][j] = x;
    }
}

//renvoie la valeur d'une case, '#' si la case est en dehors de la carte
char matrice_get(matrice* m, int i, int j){
    if(i >= 0 && i < m->lign && j >= 0 && j < m->col){
        return m->elt[i][j];
    }
    return '#';
}

void matrice_print(matrice* m){
    int i, j;
    for(i = 0; i < m->lign; i++){
        for(j = 0; j < m->col; j++){
            printf("%c ", m->elt[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

//lit la carte : "lignes colonnes" puis les cases, '#' = obstacle, le reste = case vide
//les retours a la ligne sont ignores, renvoie NULL si le fichier n'est pas bon
matrice* matrice_file(FILE* fp){
    int i, j, n, m, c;
    if(fscanf(fp, "%d %d", &n, &m) != 2 || n <= 0 || m <= 0 || n > 200 || m > 200){
        return NULL;
    }
    matrice* r = matrice_create(m, n);
    for(i = 0; i < r->lign; i++){
        for(j = 0; j < r->col; j++){
            do{
                c = fgetc(fp);
            }while(c == '\n' || c == '\r');
            if(c == EOF){
                matrice_free(r);
                return NULL;
            }
            if(c == '#'){
                r->elt[i][j] = '#';
            }
            else{
                r->elt[i][j] = ' ';
            }
        }
    }
    return r;
}

//ecrit la carte 
void matrice_save(matrice* m, FILE* fp){
    int i, j;
    fprintf(fp, "%d %d\n", m->lign, m->col);
    for(i = 0; i < m->lign; i++){
        for(j = 0; j < m->col; j++){
            fprintf(fp, "%c", m->elt[i][j]);
        }
        fprintf(fp, "\n");
    }
}
