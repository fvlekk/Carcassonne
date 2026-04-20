

#ifndef MEEPLE_H
#define MEEPLE_H
#include "game.h"

int place_meeple(tile* T, int side, player* P);
int get_meeples_player(game *G, int meeple);
game remove_meeples(game G, int meeples[6], int x, int y, int s);

#endif