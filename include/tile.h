

#ifndef TILE_H
#define TILE_H
#include "game.h"

void print_tile_info(tile T);
void print_tile(tile T, int show_meeples, int show_bg_colors);
tile rotate_tile(tile T, char direction);
int adjacent_side(int s);
void adjacent_tile(int *x, int *y, int *s);
int typecmp(char t1, char t2);
int is_in(int *tab, int value);
void append_visited_tiles(int value);

#endif
