#include "../include/loader.h"
#include "../include/map.h"
#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

int main() {

    /*We provide here a second test by first loading a file 
    and constructing the corresponding map.*/

    struct map my_map = load("./data/map_10_8_tests.txt");
    typedef struct neighbors neighbors;

    /*Then for 10 different nodes, we are given the structure of their neighbors 
    and we compare it to the structure provided by find_neighbors.*/

    /*Here, we assert comparisons for node 0*/
    neighbors neighbors_node_0 = {
	    .nb = 2,
	    .nodes = { 10, 1 },
	    .edges = { 1, 0 },
    };

    struct neighbors my_neighbors_0 = find_neighbors(my_map, 0);

    /*my_neighbors_0 corresponds to the node provided by find_neighbors,
    neighbors_node_0 corresponds to the one provided the the text file.*/
    assert(my_neighbors_0.nb == neighbors_node_0.nb);
    for(int i=0; i < my_neighbors_0.nb; i++){
        assert(my_neighbors_0.nodes[i] == neighbors_node_0.nodes[i]);
        assert(my_neighbors_0.edges[i] == neighbors_node_0.edges[i]);
    }

    /*Here, we assert comparisons for node 5*/
    neighbors neighbors_node_5 = {
	    .nb = 3,
	    .nodes = { 15, 6, 4 },
	    .edges = { 11, 10, 8 },
    };

    struct neighbors my_neighbors_5 = find_neighbors(my_map,5);
    assert(my_neighbors_5.nb == neighbors_node_5.nb);
    for(int i=0; i < my_neighbors_5.nb; i++){
        assert(my_neighbors_5.nodes[i] == neighbors_node_5.nodes[i]);
        assert(my_neighbors_5.edges[i] == neighbors_node_5.edges[i]);
    }

     /*Here, we assert comparisons for node 9*/
    neighbors neighbors_node_9 = {
	    .nb = 2,
	    .nodes = { 19, 8 },
	    .edges = { 19, 16 },
    };

    struct neighbors my_neighbors_9 = find_neighbors(my_map, 9);
    assert(my_neighbors_9.nb == neighbors_node_9.nb);
    for(int i=0; i < my_neighbors_9.nb; i++){
        assert(my_neighbors_9.nodes[i] == neighbors_node_9.nodes[i]);
        assert(my_neighbors_9.edges[i] == neighbors_node_9.edges[i]);
    }

     /*Here, we assert comparisons for node 20*/
    neighbors neighbors_node_20 = {
	    .nb = 3,
	    .nodes = { 30, 21, 10 },
	    .edges = { 41, 40, 21 },
    };

    struct neighbors my_neighbors_20 = find_neighbors(my_map, 20);
    assert(my_neighbors_20.nb == neighbors_node_20.nb);
    for(int i=0; i < my_neighbors_20.nb; i++){
        assert(my_neighbors_20.nodes[i] == neighbors_node_20.nodes[i]);
        assert(my_neighbors_20.edges[i] == neighbors_node_20.edges[i]);
    }

     /*Here, we assert comparisons for node 42*/
    neighbors neighbors_node_42 = {
	    .nb = 4,
	    .nodes = { 52, 43, 32, 41 },
	    .edges = { 85, 84, 65, 82 },
    };

    struct neighbors my_neighbors_42 = find_neighbors(my_map, 42);
    assert(my_neighbors_42.nb == neighbors_node_42.nb);
    for(int i=0; i < my_neighbors_42.nb; i++){
        assert(my_neighbors_42.nodes[i] == neighbors_node_42.nodes[i]);
        assert(my_neighbors_42.edges[i] == neighbors_node_42.edges[i]);
    }

     /*Here, we assert comparisons for node 59*/
    neighbors neighbors_node_59 = {
	    .nb = 3,
	    .nodes = { 69, 49, 58 },
	    .edges = { 119, 99, 116 },
    };

    struct neighbors my_neighbors_59 = find_neighbors(my_map, 59);
    assert(my_neighbors_59.nb == neighbors_node_59.nb);
    for(int i=0; i < my_neighbors_59.nb; i++){
        assert(my_neighbors_59.nodes[i] == neighbors_node_59.nodes[i]);
        assert(my_neighbors_59.edges[i] == neighbors_node_59.edges[i]);
    }

     /*Here, we assert comparisons for node 70*/
    neighbors neighbors_node_70 = {
	    .nb = 2,
	    .nodes = { 71, 60 },
	    .edges = { 140, 121 },
    };

    struct neighbors my_neighbors_70 = find_neighbors(my_map, 70);
    assert(my_neighbors_70.nb == neighbors_node_70.nb);
    for(int i=0; i < my_neighbors_70.nb; i++){
        assert(my_neighbors_70.nodes[i] == neighbors_node_70.nodes[i]);
        assert(my_neighbors_70.edges[i] == neighbors_node_70.edges[i]);
    }

     /*Here, we assert comparisons for node 74*/
    neighbors neighbors_node_74 = {
	    .nb = 3,
	    .nodes = { 75, 64, 73 },
	    .edges = { 148, 129, 146 },
    };

    struct neighbors my_neighbors_74 = find_neighbors(my_map, 74);
    assert(my_neighbors_74.nb == neighbors_node_74.nb);
    for(int i=0; i < my_neighbors_74.nb; i++){
        assert(my_neighbors_74.nodes[i] == neighbors_node_74.nodes[i]);
        assert(my_neighbors_74.edges[i] == neighbors_node_74.edges[i]);
    }

     /*Here, we assert comparisons for node 79*/
    neighbors neighbors_node_79 = {
	    .nb = 2,
	    .nodes = { 69, 78 },
	    .edges = { 139, 156 },
    };

    struct neighbors my_neighbors_79 = find_neighbors(my_map, 79);
    assert(my_neighbors_79.nb == neighbors_node_79.nb);
    for(int i=0; i < my_neighbors_79.nb; i++){
        assert(my_neighbors_79.nodes[i] == neighbors_node_79.nodes[i]);
        assert(my_neighbors_79.edges[i] == neighbors_node_79.edges[i]);
    }

    /*Finally, we free the malloc'd space.*/
    free(my_map.edges);

    /*If every test has been succesful, we print the following message*/
    printf("\n");
    printf("test-find-neighbors : OK!\n");

    return 0;
}