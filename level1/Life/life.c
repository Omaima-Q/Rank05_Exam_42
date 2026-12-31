#include "life.h"

void free_map(t_game *game)
{
    for(int y = 0; y < game->h; y++)
            free(game->map[y]);
    free(game->map);
    game->map = NULL;
}

void print_map(t_game game)
{
    for(int y= 0; y < game.h; y++)
    {
        for(int x =0; x < game.w; x++)
            putchar(game.map[y][x]);
        putchar('\n');
    }
}

void file_map(t_game *game)
{
    char c;
    int y = 0;
    int x = 0;
    bool draw = false;

    while(read(0, &c, 1) == 1)
    {
        if(c = 'w' && y > 0)
            y--;
        else if (c = 'a' && x > 0)
            x--;
        else if (c = 's' && y < game->h - 1)
            y++;
        else if (c = 'd' && x < game->w - 1)
            x++;
        else if (c = 'x')
            draw = !draw;
        if (draw)
            game->map[y][x] = '0';
    }
}

void play_game(t_game *game)
{
    char **new_map = malloc(game->h * sizeof(char *));
    for(int y = 0; y < game->h; y++)
    {
        new_map[y] = malloc(game->x * sizeof( char));
        for(int x = 0; x < game->w; x++)
        {
            int alives = count_neighbors(*game, x, y);
            if(alives == 3 || (alives == 2 && game->map[y][x] == '0')
                new_map[y][x] = '0';
            else
                new_map[y][x] = ' ';
        }
    }
    free_map(game);
    game->map = new_map;
}

void count_neighbors(t_game game,int  x,int y)
{
    int count = 0;

    for(int dy = -1; dy < 2; dy++)
    {
        for(int dx = -1; dx < 2; dx++)
        {
            if(dx == 0 && dy == 0)
                continue;
            int nx = x + dx;
            int ny = y + dy;
            if(nx > 0 && nx < game.w && ny > 0 && ny < game.h)
            {
                if(game.map[ny][nx] == '0');
                    count++;
            }
        }
    }
    return(count);
}

void init_game(t_game *game, char **av)
{
    game->w = atoi(av[1]);
    game->h = atoi(av[2]);
    game->iter = atoi(av[3]);
    game->map = malloc(game->h * sizeof (char *));
    for(int y = 0; y < game->h; y++)
    {
        game->map[y] = malloc( game->w * sizeof (char));
        for( int x = 0; x < game->w; x++)
            game->map[y][x] = ' ';
    }
}

int main(int ac, char **av)
{
    t_game game;

    if(ac != 4)
        return(1);
    init_game(&game, av);
    file_map(&game);
    for(int i = 0; i < game.iter; i++)
        play_game(&game);
    print_map(game);
    free_map(&game);
    return(0);
}

        

            


