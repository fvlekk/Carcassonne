#include"../include/tile.h"



void print_tile_info(tile T){
	//for debugging
	int meeples = 0, color = 1;           
	// int meeples = 1, color = 0;
	printf("Tile %d :\n", T.id);

	//affichage basique
	// printf("  %c  \n", T.sides[0].type);
	// printf("%c %c %c\n", T.sides[3].type, T.sides[4].type, T.sides[1].type);
	// printf("  %c  \n\n", T.sides[2].type);

	//affichage avec couleurs
	printf("   ");
	print_side(T.sides[0], meeples, color);
	printf("\n");
	print_side(T.sides[3], meeples, color);
	print_side(T.sides[4], meeples, color);
	print_side(T.sides[1], meeples, color);
	printf("\n");
	printf("   ");
	print_side(T.sides[2], meeples, color);
	printf("\n");
	

	printf("coords : (%d, %d)\n", T.x, T.y);
}
////////////////////////////////////////////////////////////////////////////////
void print_tile(tile T, int meeples, int color){
	printf("   ");
	print_side(T.sides[0], meeples, color);
	printf("\n");
	print_side(T.sides[3], meeples, color);
	print_side(T.sides[4], meeples, color);
	print_side(T.sides[1], meeples, color);
	printf("\n");
	printf("   ");
	print_side(T.sides[2], meeples, color);
	printf("\n");
	
}
///////////////////////////////////////////////////////////////////////
tile rotate_tile(tile T, char direction){
	side tmp1, tmp2;
		if (direction == 'R'){
		tmp1 = T.sides[1];
		T.sides[1]= T.sides[0];
		
		tmp2 = T.sides[2];
		T.sides[2]= tmp1;
		
		tmp1 = T.sides[3];
		T.sides[3]= tmp2;

		T.sides[0]= tmp1;

	}else if(direction == 'L'){
		tmp1 = T.sides[3];
		T.sides[3]= T.sides[0];
		
		tmp2 = T.sides[2];
		T.sides[2]= tmp1;
		
		tmp1 = T.sides[1];
		T.sides[1]= tmp2;

		T.sides[0]= tmp1;
	}
	return T;
}
/////////////////////////////////////////////////////////////////

int adjacent_side(int s){
	//returns the adjacent side of s on a grid
	if (s == 0) return 2;
	else if (s == 2) return 0;
	else if (s == 1) return 3;
	else if (s == 3) return 1;
	else return UND;
} 
///////////////////////////////////////////////////////////////////

void adjacent_tile(int *x, int *y, int *s){
	if (*s == 4) return;

	if (*s == 0) (*y)--;
	if (*s == 1) (*x)++;
	if (*s == 2) (*y)++;
	if (*s == 3) (*x)--;
	*s = adjacent_side(*s);
}

int typecmp(char t1, char t2){
	// compares t1 and t2, returns 1 if the same et 0 if not
	// (because we have to take into account blason and ville which are the same)
	if (t1 == t2)
		return 1;
	if ((t1 == 'c' && t2 == 'b') || (t1 == 'b' && t2 == 'c'))
		return 1;
	return 0;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
