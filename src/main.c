#include<stdlib.h>
#include<time.h>
#include "terminal.h"
#include "tetris.h"
#include "game.h"
#include "render.h"

#define TICK_MS 16
#define DROP_MS 500

static long timespec_diff_ms(struct timespec *a, struct timespec *b){
    long sec_diff = a->tv_sec - b->tv_sec;
    long nsec_diff = a->tv_nsec - b->tv_nsec;
    return sec_diff * 1000 + nsec_diff / 1000000;
}

static void handle_key(game_t *g, int key){
    switch(key){
        case 'a': game_try_move(g, -1, 0, 0); break;
        case 'd': game_try_move(g, 1, 0, 0); break;
        case 's': game_try_move(g, 0, 1, 0); break;
        case 'w': game_try_move(g, 0, 0, 1); break;
        case ' ': game_hard_drop(g); break;
        default: break;
    }
}

int main(void){
    
}