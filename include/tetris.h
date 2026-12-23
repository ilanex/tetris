#ifndef TETRIS_H
#define TETRIS_H

#define FIELD_WIDTH 10
#define FIELD_HIGHT 20

#define PIECE_TYPES 7
#define PIECE_SIZE 4
#define PIECE_ROTATIONS 4

typedef struct{
    int type;
    int rotation;
    int x, y;
} piece_t;

typedef struct{
    int cells[FIELD_HIGHT][FIELD_WIDTH];
    piece_t current;
    long score;
    long max_score;
    int game_over;
} game_t;

#endif
