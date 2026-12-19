#include<string.h>
#include "field.h"
#include "piece.h"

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

            if (fx < 0 || fx >= FIELD_WIDTH || fy >= FIELD_HIGHT){ // проверка выхода за рамки поля
                return 1;
            }

            //проверка нет ли на проверяемой позиции части уже установленной фигуры
            if (fy >= 0 && g->cells[fy][fx] != 0){ 
                return 1;
            }
        }
    }
    return 0;
}

void field_lock_piece(game_t *g){
    piece_t *p = &g->current;
    int px, py;

    for(py = 0; py < PIECE_SIZE; ++py){
        for(px = 0; px < PIECE_SIZE; ++px){
            if(!piece_get_cell(p->type, p->rotation, px, py)){
                continue;
            }

            int fx = p->x + px;
            int fy = p->y + py;

            if (fy >= 0 && fy < FIELD_HIGHT && fx >= 0 && fx < FIELD_WIDTH){
                g->cells[fx][fy] = p->type + 1;
            }
        }
    }
}