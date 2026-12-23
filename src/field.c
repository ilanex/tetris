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

            int fx = p->x + px;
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
                g->cells[fy][fx] = p->type + 1;
            }
        }
    }
}

static int row_is_full(game_t *g, int row){
    for(int x = 0; x < FIELD_WIDTH; ++x){
        if(g->cells[row][x] == 0){ //если хоть 1 символ в строке пустой => строка не full 
            return 0;
        }
    }
    return 1;
}

static void remove_row(game_t *g, int row){
    for(int y = row; y > 0; --y){ //идем по строкам снизу вверх
        for(int x = 0; x < FIELD_WIDTH; x++){ //идем по строке
            g->cells[y][x] = g->cells[y - 1][x]; //двигаем текущий элемент вниз, сдвигая таким образом всю строку вниз
        }
    }
    //сверху появляется место для новой строки, ее заполняем нулями
    for (int x = 0; x < FIELD_WIDTH; ++x){
        g->cells[0][x] = 0;
    }
}

int field_clear_lines(game_t *g){
    int y = FIELD_HIGHT - 1; //начинаем снизу поля
    int cleared = 0;

    while(y >= 0){ //идем по полю снизу вверх и через remove_row удаляем все полные строки
        if(row_is_full(g, y)){
            remove_row(g, y);
            cleared++;
        }
        else{
            y--;
        }
    }
    return cleared;
}

int field_get_drop_y(game_t *g, piece_t *p){
    piece_t ghost = *p;
    int y = p->y;

    while(!field_check_collision(g, &ghost)){
        y = ghost.y; //последняя валидная позиция
        ghost.y++; // смещаемся вниз
    }
    return y; // возвращение последнего корректного положения
}