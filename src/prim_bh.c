#include "../include/prim_bh.h"
#include "../include/maze.h"
#include "../include/map.h"
#include "../include/heap.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>


struct maze prim_bh(struct map my_map){

    /*A more advanced implementation of the prim algorithm*/
    int height = my_map.height;
    int width = my_map.width;
    int size = height*width;

    /*We initialize the calculator of the cost of the maze*/
    int cost = 0;

    /*We initialize the predecessors, current_cost and is_explored arrays*/
    int *predecessors = calloc(size, sizeof(int));
    bool is_explored[size];
    is_explored[0] = false;
    int current_cost[size];

    /*We create the binary heap that will be used for the main algorithm*/
    struct heap *my_heap  = malloc(sizeof(struct heap));
    my_heap->number_of_nodes = 0;
    my_heap->root_node = NULL;

    my_heap = insert(my_heap, 0, 0);

    for(int i=1; i < size; i++){
        is_explored[i] = false;
        predecessors[i] = -1;
        current_cost[i] = INT_MAX;
        my_heap = insert(my_heap, INT_MAX, i);

    }

    /*We arbitrary start the algorithm with the node 0, hence giving it a cost of zero*/
    //bool is_empty = false;
    predecessors[0] = -1;
    int count = size;

    /*There is the pile properly speaking, Checking if there are still nodes that havent been visited*/
    while(count > 0){

        /*Here, we use the binary heap to find the cheapest 
        node to depile*/
        bool ref = false;
        struct node_passport my_passport;
        while(ref == false){
            my_passport = extract_min(my_heap
            );
            if(is_explored[my_passport.ID] == false){
                ref = true;
            }
        }

        cost += my_passport.cost;

        /*We then visit each neighbor and, if needed, change its current cost and then predecessor*/
        struct neighbors ref_neighbors = find_neighbors(my_map, my_passport.ID);
        for(int i=0; i < ref_neighbors.nb; i++){
            int nb_i = ref_neighbors.nodes[i];
            if(is_explored[nb_i] == false){
                insert(my_heap, ref_neighbors.edges[i], nb_i);
                if(ref_neighbors.edges[i] < current_cost[nb_i]){
                    predecessors[nb_i] = my_passport.ID;
                    current_cost[nb_i] = ref_neighbors.edges[i];
                }
            }
        }

        /*The ref node has been explored, we depile it*/
        is_explored[my_passport.ID] = true;
        count--;
    }

    deallocate_node(my_heap->root_node);
    free(my_heap);

    /*Creating the maze structure and changing its height and width*/
    struct maze my_maze;
    my_maze.width = width;
    my_maze.height = height;
    my_maze.cost = cost;
    my_maze.predecessors = predecessors;
    
    return my_maze;
}