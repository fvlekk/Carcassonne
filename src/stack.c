#include"../include/stack.h"



stack pars_file(char* filename){
	FILE *f = fopen(filename, "r");

	if (f == NULL){
		printf("pars_file : erreur d'ouverture de %s\n", filename);
		exit(1);
	}

	stack S ;
	
	S.nb_tiles = NB_OF_TILES;

	size_t size;
	char *side = NULL;


	for (int j = 0 ; j < NB_OF_TILES ; j++){
		for (int i = 0 ; i < 5 ; i++){
			if (i==4){
				getdelim(&side, &size, '\n', f);
			}
			else{
				getdelim(&side, &size, ',', f);
			}
			
			if (side[0] == 'p') S.tab[j].sides[i].type = 'p';
			else if (side[0] == 'r') S.tab[j].sides[i].type = 'r';
			else if (side[0] == 'v' && side[4] == 'e') S.tab[j].sides[i].type = 'c';              //pour cité
			else if (side[0] == 'v' && side[4] == 'a') S.tab[j].sides[i].type = 'v';
			else if (side[0] == 'a') S.tab[j].sides[i].type = 'a';
			else if (side[0] == 'b') {
				S.tab[j].sides[i].type = 'b';
			}			
			else {
				printf("erreur count_points_file : erreur de lecture\n");
				printf("'%s'\n", side);
				exit(1);
			}
		}
		S.tab[j].id = j+1;
		S.tab[j].x = UND;
		S.tab[j].y = UND;
	}
	fclose(f);

	return S;
}
///////////////////////////////////////////////////////////////////////////////////////////

tile pop(stack *S){
	
		S->nb_tiles--;
		return S->tab[S->nb_tiles];
	}

////////////////////////////////////////////////////////////////////////////
void push(stack *S, tile T) {
	S->nb_tiles++;
	for (int i = S->nb_tiles ; i > 0; i--) {
            S->tab[i] = S->tab[i - 1];
        }
	S->tab[0] = T;	
	
}
/////////////////////////////////////////////////////////////////////

void shuffle(stack *S) {
    srand(time(NULL));
    for(int i = S->nb_tiles - 1; i > 0; i--) {
        int j = rand() % (i + 1);
		tile  tmp = S->tab[i];
   		S->tab[i] = S->tab[j];
    	S->tab[j] = tmp;
    }
}
