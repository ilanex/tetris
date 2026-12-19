#include<stdio.h>
#include"terminal.h"

int main(){
    terminal_enable_raw_mode();
    while(1){
        int key = terminal_read_key();
        if(key == 'q'){
            break;
        }
        if (key != -1){
            printf("%d\n", key);
        }
    }
    terminal_disable_raw_mode();
    return 0;
}