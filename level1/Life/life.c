#include "life.h"

void free_map(t_game *game)
{
    if(game->map)
    {
        for(int y =0; y < game->h; y++)
        {
            if(game->map[y])
            free(game->map[y]);
        }
        free(game->map);
        game->map = NULL;
    }
}

void print_map(t_game game)
{
    for(int y = 0; y < game.h; y++)
    {
        for(int x = 0; x < game.w; x++)
        {
            putchar(game.map[y][x]);
        }
        putchar('\n');
    }
}

int  count_neighbors(t_game game,int x,int y)
{
    int count = 0;
    for(int dy = -1; dy < 2; dy++)
    {
        for(int dx = -1; dx < 2; dx++)
        {
            if(dx == 0 && dy == 0)
                continue;
            int nx = x + dx;
            int ny = y +dy;
            if(nx >= 0 && nx < game.w && ny >= 0 && ny < game.h)
            {
                if(game.map[ny][nx] == 'O')
                    count++;
            }
        }
    }
    return(count);
}

void play_game(t_game *game)
{
    char **new_map = malloc(game->h * sizeof(char *));
    for(int y = 0; y < game->h; y++)
        new_map[y] = malloc(game->w * sizeof(char));
    for(int y = 0; y < game->h; y++)
    {
        for(int x = 0; x < game->w; x++)
        {
            int alives = count_neighbors(*game, x, y);
            if(game->map[y][x] == 'O')
            {
                if(alives == 2 || alives == 3)
                    new_map[y][x] = 'O';
                else
                    new_map[y][x] = ' ';
            }
            else
            {
                if(alives == 3)
                    new_map[y][x] = 'O';
                else
                    new_map[y][x] = ' ';
            }
        }
    }
    free_map(game);
    game->map = new_map;
}

void file_map(t_game *game)
{
    char buffer;
    int x = 0;
    int y = 0;
    bool draw = false;
    while(read(0, &buffer, 1) == 1)
    {
        switch(buffer)
        {
            case 'w' :
            {
                if(y > 0)
                    y--;
                break;
            }
            case 'a' :
            {
                if(x > 0)
                    x--;
                break;
            }
            case 's' :
            {
                if(y < game->h - 1)
                    y++;
                break;
            }
            case 'd' :
            {
                if(x < game->w - 1)
                    x++;
                break;
            }
            case 'x' :
            {
                draw = !draw;
                break;
            }
            default:
                continue;
        }
        if(draw && x >= 0 && x < game->w && y >= 0 && y < game->h)
            game->map[y][x] = 'O';
    }
}

void init_game(t_game *game,char **av)
{
    game->w = atoi(av[1]);
    game->h = atoi(av[2]);
    game->iter = atoi(av[3]);
    game->map = malloc(game->h * sizeof(char *));
    for(int y = 0; y < game->h; y++)
    {
        game->map[y]= malloc(game->w * sizeof(char ));
        for(int x = 0; x < game->w; x++)
        {
            game->map[y][x] = ' ';
        }
    }

}

int main(int ac, char **av)
{
    t_game game;

    if(ac != 4 )
        return(1);
    init_game(&game, av);
    file_map(&game);
    for(int i = 0;i < game.iter; i++)
        play_game(&game);
    print_map(game);
    free_map(&game);
    return(0);
}


