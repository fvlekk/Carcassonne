#include"../include/grid.h"



grid init_grid(){
	grid G;

	for (int i = 0 ; i < NB_OF_TILES*2-1 ; i++){
		for (int j = 0 ; j < NB_OF_TILES*2-1 ; j++){
			G.tab[i][j].id = UND;
			G.tab[i][j].x = UND;
			G.tab[i][j].y = UND;
			for (int k = 0 ; k < 5 ; k++){
				G.tab[i][j].sides[k].meeple = UND;
				G.tab[i][j].sides[k].type = ' ';
			}
		}
	}

	G.nb_tiles = 0;
	return G;
}
//////////////////////////////////////////////////////////////////////////////////////////
int is_tile_placeable(grid G, tile T, int x, int y){
	if (x <= 0 || y <= 0 || x >= NB_OF_TILES*2-1 || y>= NB_OF_TILES*2-1) return 0;
	else if (G.tab[x][y].id != UND){
		return 0;
	}
	if (G.tab[x-1][y].id == UND && G.tab[x][y-1].id == UND && G.tab[x+1][y].id == UND && G.tab[x][y+1].id == UND && G.nb_tiles > 0) return 0;
	if (G.tab[x][y-1].id != UND && y-1 >=0){
		if (!typecmp(G.tab[x][y-1].sides[2].type, T.sides[0].type)) return 0;
	}
	if (G.tab[x+1][y].id != UND && x+1 <=NB_OF_TILES*2-1){
		if (!typecmp(G.tab[x+1][y].sides[3].type, T.sides[1].type)) return 0;
	} 
	if (G.tab[x][y+1].id != UND && y+1 <= NB_OF_TILES*2-1){
		if (!typecmp(G.tab[x][y+1].sides[0].type, T.sides[2].type)) return 0;
	}
	if (G.tab[x-1][y].id != UND && x-1 >=0){
		if (!typecmp(G.tab[x-1][y].sides[1].type, T.sides[3].type)) return 0;
	} 


	return 1;
}


int place_tile(grid* G, tile T, int x, int y){
	if (!is_tile_placeable(*G, T, x, y)) return 0;
	G->tab[x][y].id = T.id;
	G->tab[x][y].sides[0] = T.sides[0];
	G->tab[x][y].sides[1] = T.sides[1];
	G->tab[x][y].sides[2] = T.sides[2];
	G->tab[x][y].sides[3] = T.sides[3];
	G->tab[x][y].sides[4] = T.sides[4];

	G->tab[x][y].sides[0].meeple = UND;
	G->tab[x][y].sides[1].meeple = UND;
	G->tab[x][y].sides[2].meeple = UND;
	G->tab[x][y].sides[3].meeple = UND;
	G->tab[x][y].sides[4].meeple = UND;

	G->tab[x][y].x = x;
	G->tab[x][y].y = y;

	G->nb_tiles++;
	

	return 1;
}

//meeples
int is_meeple(grid G, int x, int y, int s, int start){
	//checks if there's a meeple on the area of the side s of the tile at (x, y)
	//fonction récursive

	if (s < 0 || s > 4)
		return 0;

	char type = G.tab[x][y].sides[s].type;

	// conditions d'arrêt
	if ((G.tab[x][y].sides[4].type == 'a' || G.tab[x][y].sides[4].type == 'v') && G.tab[x][y].sides[4].meeple == UND && s == 4) return 0;
	int new_x = x, new_y = y, adj_side = s;
	adjacent_tile(&new_x, &new_y, &adj_side);

	if (s!= 4 && G.tab[new_x][new_y].sides[adj_side].meeple != UND) return 1;


	// on check la tuile actuelle
	if (G.tab[x][y].sides[s].meeple != UND) return 1;
	if (typecmp(G.tab[x][y].sides[4].type, type)){
		if (G.tab[x][y].sides[4].meeple != UND) return 1;
		for (int i = 0 ; i < 4 ; i++){
			if (i != s){
				if (typecmp(G.tab[x][y].sides[i].type, type)){
					if (G.tab[x][y].sides[4].meeple != UND) return 1;
				}
			}
		}
	}
	
	if (s == 4){
		// on parcourt de tous les côtes qui correspondent
		// note : ce sera toujours la première récursion car on appelle ensuite que des côtés inférieurs à 4
		for (int i = 0 ; i < 4 ; i++){
			if (typecmp(G.tab[x][y].sides[i].type, type)){
				if (G.tab[x][y].sides[i].meeple != UND) return 1;
				adj_side = i;
				new_x = x;
				new_y = y;
				adjacent_tile(&new_x, &new_y, &adj_side);
				if (G.tab[new_x][new_y].id != UND){
					return is_meeple(G, new_x, new_y, adj_side, 0);
				}
			}

		}
	}
				  
	else{
		for (int i = 0 ; i < 4 ; i++){
			if (typecmp(G.tab[x][y].sides[i].type, type) && typecmp(G.tab[x][y].sides[4].type, type)){
				if (i == s && start == 0) 
					continue;
				if (G.tab[x][y].sides[i].meeple != UND) return 1;
				adj_side = i;
				new_x = x;
				new_y = y;
				adjacent_tile(&new_x, &new_y, &adj_side);
				if (G.tab[new_x][new_y].id != UND){
					return is_meeple(G, new_x, new_y, adj_side, 0);
				}
			}

		}
		if (!typecmp(G.tab[x][y].sides[4].type, type) && start){
			adj_side = s;
			new_x = x;
			new_y = y;
			adjacent_tile(&new_x, &new_y, &adj_side);
			if (G.tab[new_x][new_y].id != UND){
				return is_meeple(G, new_x, new_y, adj_side, 0);
			}
		}
		
	}
	
	return 0;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void print_side(side S, int meeples, int color){
	if (color != 0){
		switch (S.type)
		{
		case 'b':
			
			
			printf("\033[45");       //purple
			break;
		
		case 'p':
			printf("\033[42");       //green
			break;
		
		case 'r':
			printf("\033[44");       //blue
			break;

		case 'c':
			printf("\033[43");       //yellow
			break;
		
		case 'v':
			printf("\033[41");       //red
			break;
		
		case 'a':
			printf("\033[46");       //cyan
			break;
		
		default:
			printf("\033[40");       //black
			break;
		}
		if (meeples==0) printf("m");
		else printf(";");
	}

	
	if(S.meeple != UND){
		switch (S.meeple) {
                case 0:
                    printf(" Y \033[0m"); // Yellow meeple
                    break;
                case 1:
                    printf(" R \033[0m"); // Red meeple
                    break;
                case 2: 
                    printf(" G \033[0m"); // Green meeple
                    break;
                case 3:
                    printf(" B \033[0m"); // Blue meeple
                    break;
                case 4:
                    printf(" C \033[0m"); // Cyan meeple
                    break;
                case 5:
                    printf(" M \033[0m"); // Magenta meeple
                    break;
                default:
                    printf(" W \033[0m"); // White meeple (default)
                    break;
            }}
	else{	printf("   \033[0m");
}
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void print_colors(const char* code, const char* rep) {
    printf("\033[%sm   %s   \033[0m ", code, rep);
}
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Function to print all color representations in Carcassonne
void print_carcassonne_colors() {
    // Print colored squares with their representations
    printf("Color representations in Carcassonne:\n");
    print_colors("43", "Y (City)");
    print_colors("42", "G (Field)");
    print_colors("45", "M (Coat of Arms)");
    print_colors("44", "B (Road)");
    print_colors("41", "R (Monastery)");
    print_colors("46", "C (Abbey)");
    printf("\n");
}
///////////////////////////////////////////////////////////////////////////////////////////////////////
/*
void print_side(side S, int meeples, int color) {
    // Start ANSI escape sequence for setting background color
    if (color != 0) {
        switch (S.type) {
            case 'b':
                printf("\033[45m"); // Purple background
                break;
            case 'p':
                printf("\033[42m"); // Green background
                break;
            case 'r':
                printf("\033[44m"); // Blue background
                break;
            case 'c':
                printf("\033[43m"); // Yellow background
                break;
            case 'v':
                printf("\033[41m"); // Red background
                break;
            case 'a':
                printf("\033[46m"); // Cyan background
                break;
            default:
                printf("\033[40m"); // Black background (default)
                break;
        }
        // Print meeple letter if there's a meeple on the side
        if (S.meeple != UND) {
            switch (S.meeple) {
                case 0:
                    printf("Y"); // Yellow meeple
                    break;
                case 1:
                    printf("R"); // Red meeple
                    break;
                case 2:
                    printf("G"); // Green meeple
                    break;
                case 3:
                    printf("B"); // Blue meeple
                    break;
                case 4:
                    printf("C"); // Cyan meeple
                    break;
                case 5:
                    printf("M"); // Magenta meeple
                    break;
                default:
                    printf("W"); // White meeple (default)
                    break;
            }
        } else {
            printf(" "); // Print a space if no meeple on the side
        }
    } else {
        printf("\033[%dm", color); // Set background color if no meeple
    }
    // End ANSI escape sequence for setting background color
    printf("\033[0m %c ", S.type); // Reset formatting and print the side character
}
*/
///////////////////////////////////////////////////////////////////////////////////////////////////////////

void print_grid(grid G, int meeples, int color){
	print_carcassonne_colors();
	int maxX = -1, maxY = -1;
	int minX = NB_OF_TILES*2, minY = NB_OF_TILES*2;

	for (int i = 0 ; i < NB_OF_TILES*2-1 ; i++){
		for (int j = 0 ; j < NB_OF_TILES*2-1 ; j++){
			if (G.tab[i][j].id != UND){
				if (minX > i) minX = i;
				if (minY > j) minY = j;

				if (maxX < i) maxX = i;
				if (maxY < j) maxY = j;
			}
		}
	}
	
	//Affichage :
	printf("  =====");
	printf(BOLD);
	if (minX > 0) minX--;
	if (minY > 0) minY--;
	if (maxX < NB_OF_TILES*2-1) maxX++;
	if (maxY < NB_OF_TILES*2-1) maxY++;
	for (int i = minX ; i < maxX+1 ; i++){
		if (i >= 100) printf("%d======", i);
		if (i < 100 && i >= 10) printf("=%d======", i);
		if (i < 10) printf("=%d=======", i);
	}
	printf(END_FORMAT);
	printf("\n");
	for (int j = minY ; j < maxY+1 ; j++){
		printf(" ||    ");
		for (int i = minX ; i < maxX+1 ; i++){
			if (G.tab[i][j].id != UND){
				print_side(G.tab[i][j].sides[0], meeples, color);
				
					printf("   ");
			}
			else{
				printf("      ");
			}

			//case suivante
			
				printf("   ");
		}
		printf("\n");

		printf(BOLD);
		if (j >= 100) printf("%d ", j);
		else if (j < 100 && j >= 10) printf(" %d ", j);
		else if (j < 10) printf("  %d ", j);
		printf(END_FORMAT);
		for (int i = minX ; i < maxX+1 ; i++){
			if (G.tab[i][j].id != UND){
				print_side(G.tab[i][j].sides[3], meeples, color);
				print_side(G.tab[i][j].sides[4], meeples, color);
				print_side(G.tab[i][j].sides[1], meeples, color);
			}
			else{
				printf("         ");
			}
		}
		printf("\n");
		printf(" ||    ");
		for (int i = minX ; i < maxX+1 ; i++){
			if (G.tab[i][j].id != UND){
				print_side(G.tab[i][j].sides[2], meeples, color);
				
					printf("   ");
			}
			else{
				printf("      ");
			}
				printf("   ");

		}
		printf("\n");

	}

}
