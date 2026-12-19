#include<stdlib.h>
#include "game.h"
#include "field.h"
#include "piece.h"

static void spawn_random_piece(game_t *g){
    int type = rand() % PIECE_TYPES; //случайное число от 0 до 6
    piece_spawn(&g->current, type);

}

void game_init(game_t *g){
    field_init(g);
    g->score = 0;
    g->game_over = 0;
    spawn_random_piece(g);
}

int game_try_move(game_t *g, int dx, int dy, int drotation){
    piece_t backup = g->current;

    g->current.x += dx;
    g->current.y += dy;
    g->current.rotation = (g->current.rotation + drotation + PIECE_ROTATIONS) % PIECE_ROTATIONS;

    if (field_check_collision(g, &g->current)){
        g->current = backup;
        return 0;
    }
    return 1;
}