

#ifndef GRID_H
#define GRID_H
#include "game.h"

grid init_grid();
int is_tile_placeable(grid G, tile T, int x, int y);
int place_tile(grid* G, tile T, int x, int y);
int is_meeple(grid G, int x, int y, int s, int start);
void print_side(side S, int meeples, int color);
void print_grid(grid G, int meeples, int color);

#endif