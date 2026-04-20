#include "GAME_STRUCTURES.h"
#include"grid.h"
#include"meeple.h"
#include"player.h"
#include"points.h"
#include"stack.h"
#include"tile.h"

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <time.h>
#include <sys/ioctl.h>
#include <termios.h>


#ifndef GAME_STRUCTURES
#define GAME_STRUCTURES

#define UND -1              //pour toutes les valeurs non definies, notamment à l'initialisation
#define NB_OF_TILES 72
#define VSIZE 50
#define SLEEPTIME 3.0
#define CLEAR "\033[2J\033[H"


#define BOLD "\033[1;37m"

#define CYAN "\033[36m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"

#define END_FORMAT "\033[0m"




game init_game(char* filename, int nb_players);

#endif

