#ifndef MAP_H
#define MAP_H

struct map{
    int height;
    int width;
    struct edges *edges;
};

struct edges{
    int down; 
    int right;
};

struct neighbors{
    int nb;
    int nodes[4];  
    int edges[4];
};

void print_my_map(struct map my_map);

struct neighbors find_neighbors(struct map my_map, int node);

#endif