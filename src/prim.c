#include "../include/prim.h"
#include "../include/maze.h"
#include "../include/map.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>


struct maze prim(struct map my_map){

    /*Simple implementation of the prim algorithm, even naive*/
    int height = my_map.height;
    int width = my_map.width;
    int size = height*width;

    /*We initialize the calculator of the cost of the maze*/
    int cost = 0;

    /*We initialize the predecessors, current_cost and is_explored arrays*/
    int *predecessors = calloc(size, sizeof(int));
    int current_cost[size];
    bool is_explored[size];
    is_explored[0] = false;

    for(int i=1; i < size; i++){
        current_cost[i] = INT_MAX;
        is_explored[i] = false;
        predecessors[i] = -1;
    }

    /*We arbitrary start the algorithm with the node 0, hence giving it a cost of zero*/
    current_cost[0]=0;
    predecessors[0] = -1;
    int count = size;

    /*There is the pile properly speaking, Checking if there are still nodes that havent been visited*/
    while(count > 0){

        int ref = 0;
        int min = INT_MAX;

        /*Here the goal is to depile the node with the cheapest cost*/
        for(int i=0; i < height*width; i++){
            if(is_explored[i] == false && current_cost[i] < min){
                ref = i;
                min = current_cost[i];
            }
        }

        /*We then visit each neighbor and, if needed, change its current cost and then predecessor*/
        struct neighbors ref_neighbors = find_neighbors(my_map, ref);
        for(int i=0; i < ref_neighbors.nb; i++){
            int nb_i = ref_neighbors.nodes[i];
            if(is_explored[nb_i] == false){
                if(ref_neighbors.edges[i] < current_cost[nb_i]){
                    current_cost[nb_i] = ref_neighbors.edges[i];
                    predecessors[nb_i] = ref;
                }
            }
        }

        /*The ref node has been explored, we depile it*/
        is_explored[ref] = true;

        count--;
    }


    /*Loop to calculate the total cost of the maze*/
    for (int i=0; i < size; i++){
        cost += current_cost[i];
    }

    /*Creating the maze structure and changing its height and width*/
    struct maze my_maze;
    my_maze.width = width;
    my_maze.height = height;
    my_maze.cost = cost;
    my_maze.predecessors = predecessors;
    
    return my_maze;
}