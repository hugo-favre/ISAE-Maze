#ifndef MAZE_H
#define MAZE_H

struct maze{
    int width;
    int height;
    int *predecessors;
    int cost;
};

void print_maze(struct maze my_maze);

void generate_image(struct maze my_maze, char *argv);

#endif