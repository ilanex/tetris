#include<stdio.h>
#include "render.h"
#include "piece.h"

static void build_display_grid(game_t *g, int grid[FIELD_HIGHT][FIELD_WIDTH]){
    int x, y;

    for(y = 0; y < FIELD_HIGHT; ++y){
        for(x = 0; x < FIELD_WIDTH; ++x){
            grid[y][x] = g->cells[y][x];
        }
    }

    piece_t *p = &g->current;
    for(y = 0; y < PIECE_SIZE; ++y){
        for(x = 0; x < PIECE_SIZE; ++x){
            if (!piece_get_cell(p->type, p->rotation, x, y)){
                continue;
            }

            int fx = p->x + x;
            int fy = p->y + y;
            if(fx >= 0 && fx < FIELD_WIDTH && fy >= 0 && fy < FIELD_HIGHT){
                grid[fy][fx] = p->type + 1;
            }
        }
    }
}