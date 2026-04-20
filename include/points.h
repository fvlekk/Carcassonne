

#ifndef POINTS_H
#define POINTS_H
#include "game.h"

game give_points_to_max(game G, int meeples[6], int points);
int count_points(game *G, int x, int y, int s, int start, int meeples[6], int final_evaluation);
int is_abbey_closed(game *G, int x, int y);
int ranking(game G);

#endif