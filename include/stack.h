


#ifndef STACK_H
#define STACK_H
#include "game.h"

tile pop(stack *S);
void push(stack *S, tile T);
//void place_at_base_of_stack(stack* S, tile* T);
//void copy_into(tile* Old, tile* New);
//void print_stack(stack *S);
stack pars_file(char* filename);
void shuffle(stack* S);

#endif