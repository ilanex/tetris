#include<stdio.h>
#include "terminal.h"
#include "piece.h"
#include "game.h"

int main(){
    game_t g;
    game_init(&g);

    int run = 1;
    terminal_enable_raw_mode();

    while(run){
        int key = terminal_read_key();
        int mov;

        switch (key)
        {
        case 'a': mov = game_try_move(&g, -1, 0, 0); break;
        case 'd': mov = game_try_move(&g, 1, 0, 0); break;
        case 'q': run = 0; continue;
        
        default:
            continue;
        }

        printf("x=%2d y=%2d rot=%d  %s\r\n",
               g.current.x, g.current.y, g.current.rotation, mov ? "ok" : "BLOCKED");
        fflush(stdout);
    }

    terminal_disable_raw_mode();
    return 0;
}