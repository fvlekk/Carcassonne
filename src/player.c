#include"../include/player.h"

player init_player(int id, int meeple){
	player P ;

	P.id = id;
	P.color = meeple;
	P.nb_meeple = 7;
	P.score = 0;

	return P;
}
////////////////////////////////////////////////////////////////////
void print_player(player P){
	printf("Player %s%d%s\nmeeples : ", BOLD, P.id, END_FORMAT);
	switch (P.color)
		{
		case 0:
			printf(YELLOW);
			break;
		
		case 1:
			printf(RED);
			break;
		
		case 2:
			printf(GREEN);
			break;
		
		case 3:
			printf(BLUE);
			break;
		
		case 4:
			printf(CYAN);
			break;
		
		case 5:
			printf(MAGENTA);
			break;
		
		default:
			printf("\033[37m");          //white
			break;
		}

	printf(" %d%s\n", P.nb_meeple, END_FORMAT);

	printf("score : %d\n", P.score);

}
/////////////////////////////////////////////////////////////////////////////////////////////