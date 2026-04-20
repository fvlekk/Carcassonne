#include"../include/game.h"


game init_game(char* filename, int nb_players){
	game G;
	G.deck = pars_file(filename);	
	G.deck.nb_tiles=NB_OF_TILES;
	G.nb_players = nb_players;
	G.board=init_grid();
	for (int i = 0 ; i < nb_players ; i++){
		G.players[i] = init_player(i+1, UND);
	} 

	return G;
}