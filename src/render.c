#include<stdio.h>
#include "render.h"
#include "piece.h"
#include "field.h"

//cells + piece = grid, то есть объединям уже зафиксированные фигуры с падающей на одном поле
static void build_display_grid(game_t *g, int grid[FIELD_HIGHT][FIELD_WIDTH]){
    int x, y;

    for(y = 0; y < FIELD_HIGHT; ++y){
        for(x = 0; x < FIELD_WIDTH; ++x){
            grid[y][x] = g->cells[y][x]; //локальная копия игрового поля
        }
    }

    piece_t *p = &g->current;
    int ghost_y = field_get_drop_y(g, p);

    for(y = 0; y < PIECE_SIZE; ++y){
        for(x = 0; x < PIECE_SIZE; ++x){
            if(!piece_get_cell(p->type, p->rotation, x, y)){
                continue;
            }

            int fx = p->x + x;
            int fy = ghost_y + y;
            if(fx >= 0 && fx < FIELD_WIDTH && fy >= 0 && fy < FIELD_HIGHT){
                grid[fy][fx] = -1; //для обозначения тени фигуры
            }
        }
    }

    for(y = 0; y < PIECE_SIZE; ++y){
        for(x = 0; x < PIECE_SIZE; ++x){
            if (!piece_get_cell(p->type, p->rotation, x, y)){
                continue;
            }

            int fx = p->x + x;
            int fy = p->y + y;
            if(fx >= 0 && fx < FIELD_WIDTH && fy >= 0 && fy < FIELD_HIGHT){ //проверка на колизии с границами
                grid[fy][fx] = p->type + 1;
            }
        }
    }
}

void render_draw(game_t *g){
    int grid[FIELD_HIGHT][FIELD_WIDTH];
    int x, y;

    build_display_grid(g, grid);

    printf("\x1b[H\x1b[2J"); //очистка экрана
    if (g->score > g->max_score){ //в случае если мы во время игры побили рекорд, чтобы он был актуальным
        g->max_score = g->score;
    }
    printf("Score: %ld | Record: %ld\r\n", g->score, g->max_score);
    printf("+");

    for(x = 0; x < FIELD_WIDTH; ++x){
        printf("--");
    }
    printf("+\r\n");

    for(y = 0; y < FIELD_HIGHT; ++y){
        printf("|"); // Печатаем в строке левую стенку
        for(x = 0; x < FIELD_WIDTH; ++x){ // печатаем содержимое строки
            if(grid[x][y] == 1){
                printf("[]"); //если 1 значит чета на поле есть -> []
            }
            else if (grid[x][y] == 0){
                printf("  "); //если 0 -> пустота
            }
            else{
                printf("}{"); //если -1 значит чета на поле есть -> }{ (тень)
            }
            
        }
        printf("|\r\n"); // печатаем правую стенку
    }
    printf("+");
    for(x = 0; x < FIELD_WIDTH; ++x){
        printf("--");
    }
    printf("+\r\n");

    if(g->game_over){
        printf("GAME OVER! p - quit\r\n");
    }
    else{
        printf("a/d - move, w - rotate, s - soft drop, space - hard drop, p - quit\r\n");
    }
    fflush(stdout);
}