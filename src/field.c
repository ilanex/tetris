#include<string.h>
#include "field.h"

void field_init(game_t *g){
    memset(g->cells, 0, sizeof(g->cells));
}