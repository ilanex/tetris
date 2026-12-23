#include<stdlib.h>
#include<stdio.h>
#include "game.h"
#include "field.h"
#include "piece.h"

#define HISTORY_FILE "History.txt"

#define DROP_START_MS 500 // стартовый интервал падения
#define DROP_MIN_MS 100 // минимальный интервал ниже которого не ускоряется
#define SPEED_SCORE_STEP 500 // ускорение каждые 500 очков
#define SPEED_MS_STEP 50 // ускорение на 50 мс


static void spawn_next_piece(game_t *g){ // теперь работаем не с текущей, а как бы след фигурой
    piece_spawn(&g->current, g->next_type);
    g->next_type = rand() % PIECE_TYPES; //случайное число от 0 до 6
}

static long game_load_history(void){ // возвращает максимум из файла
    FILE* f = fopen(HISTORY_FILE, "r");
    long max_record = 0;
    long s;

    if (f == NULL){
        return 0;
    }

    while (fscanf(f, "%ld", &s) == 1){
        if(s > max_record){
            max_record = s; // находим максимум в файле
        }
    }

    fclose(f);
    return max_record;
}

long game_get_drop_ms(const game_t *g){
    long speedups = g->score / SPEED_SCORE_STEP; //кол-во ускорений
    long ms = DROP_START_MS - speedups * SPEED_MS_STEP; // расчет нового времени

    if(ms < DROP_MIN_MS){
        ms = DROP_MIN_MS; //потолок скорости
    }
    return ms;
}

void game_save_history(long score){
    FILE *f = fopen(HISTORY_FILE, "a");
    if (f == NULL){
        printf("[DEBUG] fopen failed\n");
        return;
    }

    fprintf(f, "%ld\n", score);
    fclose(f);
}

void game_init(game_t *g){
    field_init(g);
    g->score = 0;
    g->game_over = 0;
    g->hold_type = -1;
    g->hold_used = 0;
    g->max_score = game_load_history();
    g->next_type = rand() % PIECE_TYPES;
    spawn_next_piece(g);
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

static void lock_and_spawn_next(game_t *g){
    int lines;

    field_lock_piece(g); // фиксируем фигуру
    lines = field_clear_lines(g); // убираем все заполненные строки и запоминаем их кол-во
    if (lines > 0){
        g->score += lines * 100; //начисляем нужное кол-во очков за соответствуещее кол-во убранных строк
    }

    spawn_next_piece(g);
    g->hold_used = 0; // hold снова доступен

    if(field_check_collision(g, &g->current)){ // если нет места для спавна
        g->game_over = 1; //конец игры
        if(g->score > 0){ // если новый рекорд, то обноляем его
            game_save_history(g->score);
        }
        
    }
}

void game_tick(game_t *g){ // 1 тик игры
    if(g->game_over){ //если мы проиграли игра останавливается, новые фигуры не падают
        return;
    }

    if(!game_try_move(g, 0, 1, 0)){ //если вниз на 1 упасть нельзя, значит оно конечно и происходит смена фигуры
        lock_and_spawn_next(g);
    }
}

void game_hard_drop(game_t *g){
    if(g->game_over){
        return;
    }

    while(game_try_move(g, 0, 1, 0)); //падаем пока можем падать вниз
    lock_and_spawn_next(g); //когда приземлились, спавним новую фигуру
}

void game_hold(game_t *g){
    int t;

    if(g->game_over || g->hold_used){
        return; // так как запас уже использован в этом ходу
    }
    t = g->current.type;

    if(g->hold_type == -1){ // если запас пуст, то просто откладываем и спавним след
        g->hold_type = t;
        piece_spawn(&g->current, g->next_type);
        g->next_type = rand() % PIECE_TYPES;
    }
    else{ // делаем обмен
        piece_spawn(&g->current, g->hold_type);
        g->hold_type = t;
    }
    if(field_check_collision(&g, &g->current)){ //если вдруг место наверху занято то проигрыш
        g->game_over = 1;
    }

    g->hold_used = 1; // теперь что-то в запасе лежит
}
