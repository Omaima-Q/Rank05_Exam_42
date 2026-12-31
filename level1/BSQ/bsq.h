#ifndef BSQ_H
#define BSQ_H

#include <stdio.h>
#include <stdlib.h>

typedef struct s_bsq
{
    char **map;
    char e, o, f;
    int  h, w;
    int  size, x, y;
} t_bsq;

#endif
