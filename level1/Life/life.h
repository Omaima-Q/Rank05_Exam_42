#ifndef LIFE_H
#define LIFE_H

#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct s_game
{
    int w;
    int h;
    int iter;
    char **map;
    
} t_game;

int count_neighbors(t_game game, int x, int y);

#endif
