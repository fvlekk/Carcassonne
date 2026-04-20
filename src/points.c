#include"../include/points.h"




int is_abbey_closed(game *G, int x, int y){
	// checks if the tile at (x;y) is an abbey and if it's closed, or if the tile at (x;y) closes an abbey or a village
	// if so, gives 9 points to the according player

	int nb_points = 0;

	if (G->board.tab[x][y].sides[4].type == 'a' || G->board.tab[x][y].sides[4].type == 'v'){
		if (G->board.tab[x][y].sides[4].meeple == UND)
			return 0;
		if (y < NB_OF_TILES*2-1 && y > 0){
			if (x>0){
				if (G->board.tab[x-1][y-1].id != UND) nb_points++;
				if (G->board.tab[x-1][y].id != UND) nb_points++;
				if (G->board.tab[x-1][y+1].id != UND) nb_points++;
			}
			if (x < NB_OF_TILES*2-1){
				if (G->board.tab[x+1][y].id != UND) nb_points++;
				if (G->board.tab[x+1][y-1].id != UND) nb_points++;
				if (G->board.tab[x+1][y+1].id != UND) nb_points++;
			}
			if (G->board.tab[x][y+1].id != UND) nb_points++;
			if (G->board.tab[x][y-1].id != UND) nb_points++;
			if (G->board.tab[x][y].id != UND) nb_points++;

		}
		if (nb_points == 9){
			int player_ind = get_meeples_player(G, G->board.tab[x][y].sides[4].meeple);
			G->players[player_ind].score += 9;
			G->players[player_ind].nb_meeple ++;
			G->board.tab[x][y].sides[4].meeple = UND;

			if (G->board.tab[x][y].sides[4].type == 'a')
				printf("\nAbbey completed, +9 points to\n\tPlayer %s%d%s\n", BOLD, G->players[player_ind].id, END_FORMAT);
			else if (G->board.tab[x][y].sides[4].type == 'v')
				printf("\nVillage completed, +9 points to\n\tPlayer %s%d%s\n", BOLD, G->players[player_ind].id, END_FORMAT);
			sleep(SLEEPTIME);
			return 1;
		}
	}

	else if (y < NB_OF_TILES*2-1 && y > 0){
		if (x>0){
			if (G->board.tab[x-1][y-1].sides[4].type == 'a' || G->board.tab[x-1][y-1].sides[4].type == 'v') 
				return is_abbey_closed(G, x-1, y-1);
			if (G->board.tab[x-1][y].sides[4].type == 'a' || G->board.tab[x-1][y].sides[4].type == 'v') 
				return is_abbey_closed(G, x-1, y);
			if (G->board.tab[x-1][y+1].sides[4].type == 'a' || G->board.tab[x-1][y+1].sides[4].type == 'v') 
				return is_abbey_closed(G, x-1, y+1);
		}
		if (x < NB_OF_TILES*2-1){
			if (G->board.tab[x+1][y].sides[4].type == 'a' || G->board.tab[x+1][y].sides[4].type == 'v') 
				return is_abbey_closed(G, x+1, y);
			if (G->board.tab[x+1][y-1].sides[4].type == 'a' || G->board.tab[x+1][y-1].sides[4].type == 'v') 
				return is_abbey_closed(G, x+1, y-1);
			if (G->board.tab[x+1][y+1].sides[4].type == 'a' || G->board.tab[x+1][y+1].sides[4].type == 'v') 
				return is_abbey_closed(G, x+1, y+1);
		}
		if (G->board.tab[x][y+1].sides[4].type == 'a' || G->board.tab[x][y+1].sides[4].type == 'v') 
			return is_abbey_closed(G, x, y+1);
		if (G->board.tab[x][y-1].sides[4].type == 'a' || G->board.tab[x][y-1].sides[4].type == 'v') 
			return is_abbey_closed(G, x, y-1);

	}
	
	return 0;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int visited_tiles[VSIZE] = {UND};      

int is_in(int *tab, int value){
	//checks if value is in tab
	int i = 0;
	while (tab[i] != UND && i < VSIZE){
		if (tab[i] == value) return 1;
		i++;
	}
	return 0;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void append_visited_tiles(int value){
	int i = 0 ;
	while (visited_tiles[i] != UND && i < VSIZE){
		i++;
	}
	if (visited_tiles[i] == UND) visited_tiles[i] = value;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

int count_points(game *G, int x, int y, int s, int start, int meeples[6], int final_evaluation){
	//checks if in area is closed
	//if !final_evalutation -> returns the number of points if closed and -1 otherwise.
	//if final evaluation 	-> always returns the number of points
	//meeples contient le nombre d'occurence de chaque meeple, meeple[i] étant le meeple de couleur i (par defaut = {0, 0, 0, 0, 0, 0})
	//fonction recursive

	if (G->board.tab[x][y].id == UND || G->board.tab[x][y].sides[s].type == 'p') return -1;

	if (start){
		for (int i = 0 ; i < VSIZE ; i++){
			visited_tiles[i] = UND;
		}
	} 
	


	if (G->board.tab[x][y].sides[s].meeple != UND){
			meeples[G->board.tab[x][y].sides[s].meeple]++;
	}

	char type = G->board.tab[x][y].sides[s].type;
	int nb_points = 0, tmp; 
	if (type == 'b'){
		if (final_evaluation)
			nb_points++;
		else
			nb_points+=2;
	}

	//      abbaye ou village
	if (s == 4 && (type == 'a' || type =='v') && !typecmp(G->board.tab[x][y].sides[0].type,type) && !typecmp(G->board.tab[x][y].sides[1].type, type) && !typecmp(G->board.tab[x][y].sides[2].type, type) && !typecmp(G->board.tab[x][y].sides[3].type, type)){      
		if (y < NB_OF_TILES*2-1 && y > 0){
			if (x>0){
				if (G->board.tab[x-1][y-1].id != UND) nb_points++;
				if (G->board.tab[x-1][y].id != UND) nb_points++;
				if (G->board.tab[x-1][y+1].id != UND) nb_points++;
			}
			if (x < NB_OF_TILES*2-1){
				if (G->board.tab[x+1][y].id != UND) nb_points++;
				if (G->board.tab[x+1][y-1].id != UND) nb_points++;
				if (G->board.tab[x+1][y+1].id != UND) nb_points++;
			}
			if (G->board.tab[x][y+1].id != UND) nb_points++;
			if (G->board.tab[x][y-1].id != UND) nb_points++;
			if (G->board.tab[x][y].id != UND) nb_points++;

		}
		if (G->board.tab[x][y].sides[4].meeple != UND){
			meeples[G->board.tab[x][y].sides[4].meeple]++;
		}
		if (nb_points == 9 || final_evaluation) return nb_points;   
		else return -1;
	}
	if (s != 4){
		if (typecmp(G->board.tab[x][y].sides[4].type, type)){
			if (G->board.tab[x][y].sides[4].meeple != UND){
				meeples[G->board.tab[x][y].sides[4].meeple]++;
			}	

			for (int i = 0 ; i < 4 ; i++){
				if (typecmp(type, G->board.tab[x][y].sides[i].type)){
					if (G->board.tab[x][y].sides[i].meeple != UND){
						meeples[G->board.tab[x][y].sides[i].meeple]++;
					}

					int new_x = x, new_y = y, new_s = i;
					adjacent_tile(&new_x, &new_y, &new_s);
					if (new_x >= NB_OF_TILES*2-1 || new_x <= 0 || new_y >= NB_OF_TILES*2-1 || new_y <= 0){ //on sort de la grille -> zone ouverte
						if (final_evaluation)
							return nb_points+1;
						else
							return -1;   
					}   
					else if (G->board.tab[new_x][new_y].id == UND){ //tuile adjacente vide -> zone ouverte
						if (final_evaluation)
							return nb_points+1;
						else
							return -1;   
					}
					else if (i != s){      //tuile adjacente non vide et existante
						if (!is_in(visited_tiles, G->board.tab[new_x][new_y].id)){
							append_visited_tiles(G->board.tab[new_x][new_y].id);
							tmp = count_points(G, new_x, new_y, new_s, 0, meeples, final_evaluation);
							if (final_evaluation && tmp == -1){
								nb_points+=1;
							}

							else if (tmp != -1){
								if ((type == 'c' || type == 'b') && !final_evaluation){
									nb_points+=tmp+2;
								}
								else{
									nb_points+=tmp+1;
								}
							}
							else {
								return-1;
							}
							// return nb_points;           //jsp si il faut return mtn
						}
					}   

				}
			} 

		}
		else{ //[4].type != type
			int new_x = x, new_y = y, new_s = s;
			adjacent_tile(&new_x, &new_y, &new_s);
			if (new_x >= NB_OF_TILES*2-1 || new_x <= 0 || new_y >= NB_OF_TILES*2-1 || new_y <= 0){ //on sort de la grille -> zone ouverte
				if (final_evaluation)
					return nb_points+1;
				else
					return -1;    
			}
			else if (G->board.tab[new_x][new_y].id == UND){ //tuile adjacente vide -> zone ouverte
				if (final_evaluation)
					return nb_points+1;
				else
					return -1;   
			} 
			else if (start == 0){
				if (G->board.tab[new_x][new_y].sides[new_s].meeple != UND){
					meeples[G->board.tab[new_x][new_y].sides[new_s].meeple]++;
				}
				if ((type == 'b' || type == 'c') && !final_evaluation) return nb_points+2;
				else return nb_points+1;
			} 
			else {      //tuile adjacente non vide et existante
				if (!is_in(visited_tiles, G->board.tab[new_x][new_y].id)){
					append_visited_tiles(G->board.tab[new_x][new_y].id);
					tmp = count_points(G, new_x, new_y, new_s, 0, meeples, final_evaluation);
					if (final_evaluation && tmp == -1){
						nb_points+=1;
					}
					
					else if (tmp != -1) {
						if ((type == 'c' || type == 'b') && !final_evaluation){
							nb_points+=tmp+2;
						}
						else{
							nb_points+=tmp+1;

						}
					}
					else {
						return-1;
					}
					// return nb_points;           //jsp si il faut return mtn

				}
			}   

		}
	}
	else{	//s == 4
		for (int i = 0 ; i < 4 ; i++){
			if (typecmp(type, G->board.tab[x][y].sides[i].type)){
				tmp = count_points(G, x, y, i, 0, meeples, final_evaluation);
				if (tmp != -1 || final_evaluation) 
					if ((type == 'c' || type == 'b') && !final_evaluation){
						nb_points+=tmp+2;
					}
					else{
						nb_points+=tmp+1;
					}
				else {
					return-1;
				}
			}
		}
	}

	
	if (nb_points == 0 || (nb_points == 2 && type=='b' && !final_evaluation) || (nb_points == 1 && type=='b' && final_evaluation) || type == 'p') return -1;
	return nb_points;

}
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
game give_points_to_max(game G, int meeples[6], int points){
	//get the players who deserve the points      
		//on doit utiliser un tableau plutôt qu'une variable car il peut y avoir plusieurs joueurs qui ont un meeple
	if (points <= 0) return G ;
	int player_max[G.nb_players];
	memset(player_max, UND, G.nb_players*sizeof(int));
	int max = meeples[0];
	int i, j;
	for (i = 1 ; i < 6 ; i++){
		if (meeples[i] > max){
			memset(player_max, UND, G.nb_players*sizeof(int));
			player_max[0] = get_meeples_player(&G, i);
			max = meeples[i];
		}
		else if (meeples[i] > 0 && meeples[i] == max){
			j = 0;
			while (player_max[j] != UND) j++;
			player_max[j] = get_meeples_player(&G, i);
		}
	}


	//give points to player_max
	if (player_max[0] != UND && G.board.nb_tiles < NB_OF_TILES){		//on n'affiche pas si c'est la fin de la partie
		i = 0;
		int ind;
		printf("\nArea completed, +%d points to \t ", points);
		while (player_max[i] != UND){
			ind = player_max[i];
			G.players[ind].score += points;
			usleep(500000);  
			printf("\tPlayer %s%d%s\n", BOLD, G.players[ind].id, END_FORMAT);
			i++;
		} 	
		sleep(SLEEPTIME);
	}
	return G;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
int ranking(game G){
	//returns the index of the winner 

	int i;
	int players_ind[G.nb_players];
	for (i = 0 ; i < G.nb_players ; i++){
		players_ind[i] = i;
	}

	int sorted = 0, tmp;

	// tri 
	do {
		sorted = 1;
		for (i = 0 ; i < G.nb_players-1 ; i++){
			if (G.players[players_ind[i+1]].score <= G.players[players_ind[i]].score)
				continue;
			sorted = 0;
			tmp = players_ind[i+1];
			players_ind[i+1] = players_ind[i];
			players_ind[i] = tmp;
		}
	} while (!sorted);

	printf("RANKING\n\n");
	for (i = 0 ; i < G.nb_players ; i++){
		usleep(500000);
		printf("#%d: Player %s%d%s\n", i+1, BOLD, G.players[players_ind[i]].id, END_FORMAT);
		printf("\t%d points\n\n", G.players[players_ind[i]].score);
	}

	sleep(SLEEPTIME);

	int winner = players_ind[0];


	return winner;
}
*/

int ranking(game G) {
    // Returns the index of the winner

    int i;
    int players_ind[G.nb_players];
    for (i = 0; i < G.nb_players; i++) {
        players_ind[i] = i;
    }

    int sorted = 0, tmp;

    // Sort players by score
    do {
        sorted = 1;
        for (i = 0; i < G.nb_players - 1; i++) {
            if (G.players[players_ind[i + 1]].score <= G.players[players_ind[i]].score)
                continue;
            sorted = 0;
            tmp = players_ind[i + 1];
            players_ind[i + 1] = players_ind[i];
            players_ind[i] = tmp;
        }
    } while (!sorted);

    // Get terminal width and height
    struct winsize w;
    ioctl(0, TIOCGWINSZ, &w);
    int terminal_width = w.ws_col;
    int terminal_height = w.ws_row;

    // Calculate starting position for centering horizontally and vertically
    int  total_text_height = G.nb_players * 3;
    int starting_row = (terminal_height - total_text_height) / 2;
    printf("\033[%d;0H", starting_row); // Move cursor to starting row
    for (i = 0; i < G.nb_players; i++) { 
        int starting_column = (terminal_width - 21) / 2;
        printf("\033[%d;%dH", starting_row + i * 3 + 1, starting_column); // Move cursor to starting column
        usleep(500000);
        printf("#%d: Player %s%d%s\n", i + 1, BOLD, G.players[players_ind[i]].id, END_FORMAT);
        printf("\033[%d;%dH\t%d points\n\n", starting_row + i * 3 + 1, starting_column + 21 + 1, G.players[players_ind[i]].score);
    }

    sleep(SLEEPTIME);

    int winner = players_ind[0];

    return winner;
}

