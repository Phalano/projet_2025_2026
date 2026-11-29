#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "jeu.h"

int sauvegarder_partie(Jeu *jeu, char *nom);
Jeu *charger_partie(char *nom);

#endif
