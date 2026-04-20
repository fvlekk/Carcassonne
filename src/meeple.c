#include"../include/meeple.h"


int place_meeple(tile* T, int side, player* P){
	if (T->sides[side].meeple != UND || P->nb_meeple <= 0){
		return 0;
	} 
	T->sides[side].meeple = P->color;
	P->nb_meeple--;
	return 1;
}
////////////////////////////////////////////////////////////////////////////////
int get_meeples_player(game *G, int meeple){
	for (int i = 0 ; i < G->nb_players ; i++){
		// if (G->players[i]->meeple_color == meeple) return i;
		if (G->players[i].color == meeple){
			return i;
		}
	}
	return UND;
}
/////////////////////////////////////////////////////////////////////////////////////////////////////////


game remove_meeples(game G, int meeples[6], int x, int y, int s){
	
	char type = G.board.tab[x][y].sides[s].type;
	int empty[6] = {0};
	int i;

	if (type == 'a' || type == 'v'){
		meeples[G.board.tab[x][y].sides[4].meeple]--;
		G.board.tab[x][y].sides[4].meeple = UND;
		return G;
	}

	int X = x, Y = y, S = s;
	int visited_tiles[VSIZE] = {UND};
	if (s == 4){
		for (i = 0 ; i < 4 ; i++){
			if (typecmp(type, G.board.tab[x][y].sides[i].type)){
				S = i;
				adjacent_tile(&X, &Y, &S);
				break;
			}
		}
	}

	int j = 0;
	int is_in_visited_tiles = 0;
	while (memcmp(meeples, empty, 6*sizeof(int)) != 0){

		//on verifie si la tuile courante a des meeples
		if (typecmp(type, G.board.tab[X][Y].sides[4].type)){
			for (i = 0 ; i < 5 ; i++){
				if (typecmp(type, G.board.tab[X][Y].sides[i].type) && G.board.tab[X][Y].sides[i].meeple !=UND){
					meeples[G.board.tab[X][Y].sides[i].meeple]--;
					int ind = get_meeples_player(&G, G.board.tab[X][Y].sides[i].meeple);
					G.players[ind].nb_meeple++;
					G.board.tab[X][Y].sides[i].meeple = UND;
				}
			}
		}
		else{
			if (G.board.tab[X][Y].sides[S].meeple != UND){
				meeples[G.board.tab[X][Y].sides[S].meeple]--;
				int ind = get_meeples_player(&G, G.board.tab[X][Y].sides[S].meeple);
				G.players[ind].nb_meeple++;
				G.board.tab[X][Y].sides[S].meeple = UND;
			}
		}

		j = 0;
		while (visited_tiles[j] != UND && visited_tiles[j] != 0 && j < VSIZE) j++;
		visited_tiles[j] = G.board.tab[X][Y].id;


		// on définit les nouveaux X, Y et S pour le parcours
		if (typecmp(type, G.board.tab[X][Y].sides[4].type)){
			for (i = 0 ; i < 4 ; i++){
				if (typecmp(type, G.board.tab[X][Y].sides[i].type)){
					S = i;
					adjacent_tile(&X, &Y, &S);

					// on vérifie que la tuile existe
					if (G.board.tab[X][Y].id == UND){
						if (i==3) 
							return G;
						else
							continue;
					}

					// on break que si la tuile n'est pas dans visited_tiles
					j = 0;
					is_in_visited_tiles = 0;
					while (visited_tiles[j] != UND && visited_tiles[j] != 0 && j < VSIZE){
						if (visited_tiles[j] == G.board.tab[X][Y].id)
							is_in_visited_tiles = 1;
						j++;
					}
					if (!is_in_visited_tiles)
						break;
				}


				if (i == 3) return G;
			}
		}
		else{
			adjacent_tile(&X, &Y, &S);
			// on vérifie que la tuile existe
			if (G.board.tab[X][Y].id == UND)
				return G;

			// si dans visited_tiles -> on return G
			j = 0;
			is_in_visited_tiles = 0;
			while (visited_tiles[j] != UND && visited_tiles[j] != 0 && j < VSIZE){
				if (visited_tiles[j] == G.board.tab[X][Y].id)
					return G;
				j++;
			}
		}


	}

	return G;

}



