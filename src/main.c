#include<stdio.h>
#include "terminal.h"
#include "piece.h"

int main(){
    for(int rotat = 0; rotat < 4; ++rotat){
        for(int y = 0; y < 4; ++y){
            for(int x = 0; x < 4; ++x){
                if(piece_get_cell(2, rotat, x, y)){
                    printf("X");
                }
                else{
                    printf(".");
                }
            }
        printf("\n");
        }
        printf("------------\n");
    }
}