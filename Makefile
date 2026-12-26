CC = gcc
CFLAGS = -Wall
OPT = -O3
OBJ = obj/tile.o obj/player.o obj/game.o obj/meeple.o obj/grid.o obj/points.o obj/stack.o 

main: obj/main.o $(OBJ)
	$(CC) $(OPT) $< $(OBJ) -o $@

obj/main.o: main.c | obj
	$(CC) -c $(CFLAGS) $< -o $@

obj/%.o : src/%.c | obj
	$(CC) -c $(CFLAGS) $< -o $@


obj:
	mkdir -p obj

clean: 
	rm -f obj/*.o main


.PHONY: clean
