#include "bsq.h"

int min3(int a, int b, int c)
{
    if (b < a)
        a = b;
    if (c < a)
        a = c;
    return (a);
}

void free_map(char **map)
{
    for (int i = 0; map[i]; i++)
        free(map[i]);
    free(map);
}

int load_header(FILE *fl, t_bsq *b)
{
    if (fscanf(fl, "%d %c %c %c\n", &b->h, &b->e, &b->o, &b->f) != 4)
        return (1);
    if (b->h <= 0 || b->e == b->o || b->e == b->f || b->o == b->f)
        return (1);
    return (b->e < 32 || b->e > 126 || b->o < 32 || b->o > 126
        || b->f < 32 || b->f > 126);
}

int load_map(FILE *fl, t_bsq *b)
{
    for (int y = 0; y < b->h; y++)
    {
        size_t cap = 0;
        int len = getline(&b->map[y], &cap, fl) - 1;

        if (len < 1 || b->map[y][len] != '\n')
            return (1);
        b->map[y][len] = '\0';
        if (y == 0)
            b->w = len;
        if (len != b->w)
            return (1);
        for (int x = 0; x < len; x++)
            if (b->map[y][x] != b->e && b->map[y][x] != b->o)
                return (1);
    }
    return (0);
}

void find_bsq(t_bsq *b)
{
    int m[b->h][b->w];

    for (int y = 0; y < b->h; y++)
    {
        for (int x = 0; x < b->w; x++)
        {
            if (b->map[y][x] == b->o)
                m[y][x] = 0;
            else if (y == 0 || x == 0)
                m[y][x] = 1;
            else
                m[y][x] = min3(m[y][x - 1], m[y - 1][x - 1], m[y - 1][x]) + 1;
            if (m[y][x] > b->size)
            {
                b->size = m[y][x];
                b->y = y - b->size + 1;
                b->x = x - b->size + 1;
            }
        }
    }
}

void print_bsq(t_bsq *b)
{
    for (int y = b->y; y < b->y + b->size; y++)
        for (int x = b->x; x < b->x + b->size; x++)
            b->map[y][x] = b->f;
    for (int y = 0; y < b->h; y++)
        fprintf(stdout, "%s\n", b->map[y]);
}

void bsq(FILE *fl)
{
    t_bsq b = {0};
    int err = 1;

    if (fl && load_header(fl, &b) == 0)
        b.map = calloc((size_t)b.h + 1, sizeof(char *));
    if (b.map)
    {
        err = load_map(fl, &b);
        if (!err)
        {
            find_bsq(&b);
            print_bsq(&b);
        }
        free_map(b.map);
    }
    if (err)
        fprintf(stderr, "Error: invalid map\n");
}

int main(int ac, char **av)
{
    if (ac == 1)
        bsq(stdin);
    for (int i = 1; i < ac; i++)
    {
        FILE *fl = fopen(av[i], "r");

        bsq(fl);
        if (fl)
            fclose(fl);
        if (i < ac - 1)
            fprintf(stdout, "\n");
    }
    return (0);
}

		
