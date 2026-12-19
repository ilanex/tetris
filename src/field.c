#include<string.h>
#include "field.h"

void field_init(game_t *g){
    memset(g->cells, 0, sizeof(g->cells));
}

int field_check_collision(game_t *g, piece_t *p){
    int px, py;

    //Для каждой закрашенной части фигуры (X) проверяем не вылезает ли она за рамки, нет ли коллизии
    for (py = 0; py < PIECE_SIZE; ++py){
        for (px = 0; px < PIECE_SIZE; ++px){
            if(!piece_get_cell(p->type, p->rotation, px, py)){
                continue;
            }

            int fx = p->x + py;
            int fy = p->y + py;

            if (fx < 0 || fx >= FIELD_WIDTH || fy >= FIELD_HIGHT){
                return 1;
            }

            if (fy >= 0 && g->cells[fy][fx] != 0){
                return 1;
            }
        }
    }
    return 0;
}