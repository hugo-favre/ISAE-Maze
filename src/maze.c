#include <stdio.h>
#include <stdlib.h>
#include "../include/maze.h"

void print_maze(struct maze my_maze){

    /*Here the prim function has already provided us the maze structure,
    all there is left to do is to print it, using spaces ( ) for possible
    paths and # for walls*/
    int height = my_maze.height;
    int width = my_maze.width;
    
    int array[2*height-1][2*width-1];
    /*We create an array of size 2*height-1 by 2*width-1 in order for it
    to contain nodes and links between nodes*/

    for(int i=0; i < 2*height -1; i++){
        for(int j=0; j < 2*width -1; j++){
            if(i%2 == 0 && j%2 == 0){
                array[i][j] = 0;
                /*Every time there is a node, array takes the value zero, 
                which will be given every time there is a path*/
            }
            else{
                array[i][j] = 1;
                /*Everywhere else, array is initialized with ones*/
            }
        }
    }

    /*Then comes the loop modifying links that create paths*/
    for(int k= height*width -1; k>0; k--){

        /*For every node, we calculate the corresponding row and collumn on the array*/
        int row = k/width;
        int col = k % width;

        int pred = my_maze.predecessors[k];
        /*By comparing the number of the predecessor and the current node,
        we are able to modify one value of the array corresponding to the link.
        This strategy is not modified by the number of neighbors of the current link, 
        as it simply searchs the predessor and compare it to the 4 possibilities*/
        if(pred == k +1){
            array[2*row][2*col +1] = 0;
        }
        if(pred == k -1){
            array[2*row][2*col -1] = 0;
        }
        if(pred == k +width){
            array[2*row +1][2*col] = 0;
        }
        if(pred == k -width){
            array[2*row -1][2*col] = 0;
        }
    }

    /*We start by printing the upper boundary of the maze*/
    printf("\n");
    for(int j=0; j < 2*width +1; j++){
        printf("#");
    }

    /*From there, its quite simple : we simply print a ( ) when there's a zero,
    and we print a # when there's a one*/
    for (int i = 0; i < 2*height -1; i++) {
        printf("\n");
        printf("#");
        /*In each line, we print the right boundary*/

        for(int j=0; j < 2*width -1; j++){
            if(array[i][j] == 0){
                printf(" ");
            }
            else{
                printf("#");
            }
        }
        printf("#"); 
        /*In each line, we print the right boundary*/
    }
    printf("\n");

    /*We end by printing the upper boundary of the maze*/
    for(int j=0; j < 2*width +1; j++){
        printf("#");
    }
    printf("\n");
    printf("\n");
}


void generate_image(struct maze my_maze, char *filename){

    /*There, it is really the same principle as the print_maze function, 
    simply providing a .pbm file and filling it with zeros and ones*/

    /*We first open the file with the given filename*/
    FILE *p_file = NULL;
    p_file = fopen(filename, "w");

    if (p_file == NULL) {
        fprintf(stderr, "Cannot write to file !\n");
        exit(EXIT_FAILURE);
    }

    /*In order for the maze to show correctly, the first two lines have 
    to be "P1" and the dimensions of the maze*/
    fprintf(p_file, "P1\n");
    fprintf(p_file, "%d %d\n", 2*my_maze.width+1, 2*my_maze.height+1);

    /*From there, the idea really is the same as print_maze*/
    int height = my_maze.height;
    int width = my_maze.width;

    /*We start by printing the upper boundary of the maze*/
    for(int j=0; j < width; j++){
        fprintf(p_file, "1 1 ");
    }
    fprintf(p_file, "1\n ");

    for (int i = 0; i < height -1; i++) {

        /*We here print the left boundary of the maze*/
        fprintf(p_file, "1 ");

        for(int j=0; j <  width -1; j++){
            fprintf(p_file, "0 ");
            if(my_maze.predecessors[i*width +j+1] == i*width +j || my_maze.predecessors[i*width +j] == i*width +j+1){
                fprintf(p_file, "0 ");
            }
            else{
                fprintf(p_file, "1 ");
            }
        }
        
        /*Last node of the line*/
        fprintf(p_file, "0 1 \n");
    
        /*We here print the right boundary of the maze*/
        fprintf(p_file, "1 ");

        /*We here print the vertical links between the nodes*/
        for(int j=0; j < width -1; j++){
            if(my_maze.predecessors[(i+1)*width +j] == i*width +j || my_maze.predecessors[i*width +j] == (i+1)*width +j){
                fprintf(p_file, "0 1 ");
            }
            else{
                fprintf(p_file, "1 1 ");
            }
        }

        if(my_maze.predecessors[(i+2)*width -1] == (i+1)*width -1 || my_maze.predecessors[(i+1)*width -1] ==(i+2)*width -1) {
                fprintf(p_file, "0 1\n");
            } else {
                fprintf(p_file, "1 1\n");
            }    
    }

    fprintf(p_file, "1 ");

    for(int i=0; i<width -1; i++){
        if (my_maze.predecessors[(height-1)*width + i+1] == (height-1)*width + i || my_maze.predecessors[(height-1)*width + i] == (height-1)*width + i +1) {
            fprintf(p_file, "0 0 ");
        } else {
            fprintf(p_file, "0 1 ");
        }
    }
    /*We end by printing the lower boundary of the maze*/
    fprintf(p_file, "0 1\n");
    for(int j=0; j < width; j++){
        fprintf(p_file, "1 1 ");
    }
    fprintf(p_file, "1\n");

    /*Closing of the file*/
    fclose(p_file);
    p_file = NULL;
}
