#include "../include/loader.h"
#include "../include/map.h"
#include <stdio.h>
#include <stdlib.h>

struct map load(char *filename) {
    /*We are testing if a filename has been given*/

    /* We open the file. The filename is the argument of the function*/
    FILE *p_file = NULL;

    p_file = fopen(filename, "r");

    if (p_file == NULL) {
        fprintf(stderr, "Cannot read file %s!\n", filename);
        exit(EXIT_FAILURE);
    }

    /* We read the dimensions on the first line*/
    int width         = 0;
    int height        = 0;
    int fscanf_result = 0;

    fscanf_result = fscanf(p_file, "%d %d\n", &width, &height);

    if (fscanf_result != 2) {
        fprintf(stderr, "First line is not syntactically correct!\n");
        exit(EXIT_FAILURE);
    }
    
    /* Each following line is composed of two integer values, representing down and right*/
    int down = 0;
    int right = 0;
    struct edges *edges = malloc(height*width*sizeof(struct edges));

    for (int i = 0; i < height * width; i++) {
        fscanf_result = fscanf(p_file, "%d %d",
                               &down, &right);

        if (fscanf_result != 2) {
            fprintf(stderr, "Line %d is not syntactically correct!\n", i + 2);
            exit(EXIT_FAILURE);
        }

        edges[i].down = down;
        edges[i].right = right;

    }

    /*We finally create the map, with first height and width that were saved
    and then the edges structures created step by step*/
    struct map map1;
    map1.height = height;
    map1.width = width;
    map1.edges = edges;

    fclose(p_file);

    return map1;
}
