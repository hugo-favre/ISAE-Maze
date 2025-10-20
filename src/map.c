#include "../include/map.h"
#include <stdio.h>
#include <stdlib.h>

void print_my_map(struct map my_map){
    /*We simply print the graphe used as parameter to then build the maze*/

    int height = my_map.height;
    int width = my_map.width;
    struct edges* edges = my_map.edges;
    /*We name the parameters*/

    for(int i=0; i < height; i++){
        for(int j=0; j < width; j++){
            int right = edges[i*width +j].right;
            printf("o - %3d - ",right); 
            /*We print the line of nodes and the horizontal links between them*/
        }
        printf("\n");

        for(int j=0; j < width; j++){
            printf("|         ");
            /*Links for better visualization*/
        }
        printf("\n");
        for(int j=0; j < width; j++){
            int down = edges[i*width +j].down;
            printf("%3d       ",down);
            /*We print the vertical links between the nodes*/
        }
        printf("\n");
        for(int j=0; j < width; j++){
            printf("|         ");
            /*Links for better visualization*/
        }
        printf("\n");
    }
}

struct neighbors find_neighbors(struct map my_map, int node){
    /*We construct the neighbors of a specified node*/

    struct neighbors my_neighbors;
    int height = my_map.height;
    int width = my_map.width;
    /*We name the neighbors*/

    if(node == 0 || node == height*width -1 || node == width-1 || node == (height-1)*width){
        /*In this case, node is one of the edges*/
        my_neighbors.nb = 2;
        if(node == 0){
            /*Textbook cases, only 4 possibilities so we define them one by one*/
            my_neighbors.nodes[0] = width;
            my_neighbors.nodes[1] = 1;
            my_neighbors.edges[0] = my_map.edges[node].down;
            my_neighbors.edges[1] = my_map.edges[node].right;   
        }
        if(node == width-1){
            /*Textbook cases, only 4 possibilities so we define them one by one*/
            my_neighbors.nodes[0] = node + width;
            my_neighbors.nodes[1] = node - 1;
            my_neighbors.edges[0] = my_map.edges[node].down;
            my_neighbors.edges[1] = my_map.edges[node-1].right;
        }
        if(node == (height-1)*width){
            /*Textbook cases, only 4 possibilities so we define them one by one*/
            my_neighbors.nodes[0] = node + 1;
            my_neighbors.nodes[1] = node - width;
            my_neighbors.edges[0] = my_map.edges[node].right;
            my_neighbors.edges[1] = my_map.edges[node-width].down;
        }
        if(node == height*width -1){
            /*Textbook cases, only 4 possibilities so we define them one by one*/
            my_neighbors.nodes[0] = node - width;
            my_neighbors.nodes[1] = node - 1;
            my_neighbors.edges[0] = my_map.edges[node-width].down;
            my_neighbors.edges[1] = my_map.edges[node-1].right;
        }
    }
    else if(node < width || node > (height-1)*width || (node % width) == 0 || (node % width) == width-1){
        /*In this case, node is on the limit of the maze*/
        my_neighbors.nb = 3;
        if(node < width){
            /*In this case, node is on the top limit of the maze*/
            my_neighbors.nodes[0] = node + width;
            my_neighbors.nodes[1] = node + 1;
            my_neighbors.nodes[2] = node - 1;
            my_neighbors.edges[0] = my_map.edges[node].down;
            my_neighbors.edges[1] = my_map.edges[node].right; 
            my_neighbors.edges[2] = my_map.edges[node-1].right;  
        }
        if(node > (height-1)*width){
            /*In this case, node is on the bottom limit of the maze*/
            my_neighbors.nodes[0] = node + 1;
            my_neighbors.nodes[1] = node - width;
            my_neighbors.nodes[2] = node - 1;
            my_neighbors.edges[0] = my_map.edges[node].right;
            my_neighbors.edges[1] = my_map.edges[node-width].down; 
            my_neighbors.edges[2] = my_map.edges[node-1].right;
        }
        if((node % width) == width-1){
            /*In this case, node is on the right limit of the maze*/
            my_neighbors.nodes[0] = node + width;
            my_neighbors.nodes[1] = node - width;
            my_neighbors.nodes[2] = node - 1;
            my_neighbors.edges[0] = my_map.edges[node].down;
            my_neighbors.edges[1] = my_map.edges[node-width].down; 
            my_neighbors.edges[2] = my_map.edges[node-1].right;
        }
        if((node % width) == 0){
            /*In this case, node is on the left limit of the maze*/
            my_neighbors.nodes[0] = node + width;
            my_neighbors.nodes[1] = node + 1;
            my_neighbors.nodes[2] = node - width;
            my_neighbors.edges[0] = my_map.edges[node].down;
            my_neighbors.edges[1] = my_map.edges[node].right; 
            my_neighbors.edges[2] = my_map.edges[node-width].down;
        }
    }
    else{
        /*In this case, we are in the middle of the maze : we 
        are sure to have 4 neighbors and their definition is easy*/
        my_neighbors.nb =4;
        my_neighbors.nodes[0] = node + width;
        my_neighbors.nodes[1] = node + 1;
        my_neighbors.nodes[2] = node - width;
        my_neighbors.nodes[3] = node - 1;
        my_neighbors.edges[0] = my_map.edges[node].down;
        my_neighbors.edges[1] = my_map.edges[node].right; 
        my_neighbors.edges[2] = my_map.edges[node-width].down;
        my_neighbors.edges[3] = my_map.edges[node-1].right;

    }
    return my_neighbors;
}