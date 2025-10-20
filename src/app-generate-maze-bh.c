#include "../include/maze.h"
#include "../include/map.h"
#include "../include/loader.h"
#include "../include/prim_bh.h"
#include "../include/heap.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]){

    /*Final generator for the naive implementation, 
    creating the .pbm file*/

    struct map my_map = load(argv[1]);
    struct maze my_maze = prim_bh(my_map);

    /*Ici, il faut libérer l'espace mémoire alloué à la map my_map, qui n'est plus utilisé.*/
    free(my_map.edges);

    print_maze(my_maze);
    generate_image(my_maze, argv[2]);
    free(my_maze.predecessors);

    return 0;
}
