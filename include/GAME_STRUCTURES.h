#ifndef GAME_H
#define GAME_H

typedef struct cote{
	char type;
	int meeple;
}side;


typedef struct tuile{
	int id;                 //if == UND (-1) -> vide
	int x, y;               //coordonnees sur la grille, initialisees a -1           
	side sides[5];            //5 cotes
}tile;


typedef struct pioche{
	tile tab[72];
	int nb_tiles;
}stack;


typedef struct grille{
    int nb_tiles;
	tile tab[143][143];
	
}grid;


typedef struct joueur{
	int id;
	int color;
	int nb_meeple;
	int score;
}player;

typedef struct jeux{
    int nb_players;
    player players[7];
    stack deck;
    grid board;
}game;

#endif // GAME_STRUCTURES
