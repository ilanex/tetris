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

int main(){
    
}