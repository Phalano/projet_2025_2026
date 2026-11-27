#ifndef MAP_H
#define MAP_H
#include <stdio.h>


int map_create(int col, int lign);
int map_correct(FILE* map);
int exists(const char *fname);

#endif
