#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jeu.h"
#include "menu.h"

int main(void)
{
    Jeu *jeu;
    int perdu;

    srand(time(NULL));
    jeu = menu_depart();
    while (jeu != NULL) {
        perdu = jouer(jeu);
        if (!menu_fin(&jeu, perdu)) {
            break;
        }
    }
    liberer_jeu(jeu);
    printf("Au revoir\n");
    return 0;
}
