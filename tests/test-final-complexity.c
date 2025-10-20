#include "../include/prim_full.h"
#include "../include/loader.h"
#include "../include/map.h"
#include "../include/heap.h"
#include "../include/maze.h"
#include <stdio.h>
#include <stdlib.h>
#include "time.h"

int main(){


    /*This program evaluates the time complexity in which the map 
    structure created by the load function of this map is transformed 
    into a maze structure by the functions prim and prim-bh.*/

    /*The objective here, is clearly to give numbers advocating 
    for the efficacity of the second version of the algorithm*/

    /*We evaluate the time for map_2_3_42.txt*/
    struct map my_map_2 = load("./data/map_2_3_42.txt");

    clock_t start_naive_2 = clock();
    struct maze naive_maze_2 = prim(my_map_2);
    clock_t end_naive_2 = clock();
    double elapsed_time_naive_2 = (double) (end_naive_2 - start_naive_2) / CLOCKS_PER_SEC;

    clock_t start_bh_2 = clock();
    struct maze bh_maze_2 = prim_bh(my_map_2);
    clock_t end_bh_2 = clock();
    double elapsed_time_bh_2 = (double) (end_bh_2 - start_bh_2) / CLOCKS_PER_SEC;

    /*We then free the alloc'd space to the map and maze structures*/
    free(my_map_2.edges);
    free(naive_maze_2.predecessors);
    free(bh_maze_2.predecessors);

    /*We evaluate the time for map_4_5_76.txt*/

    struct map my_map_4 = load("./data/map_4_5_76.txt");

    clock_t start_naive_4 = clock();
    struct maze naive_maze_4 = prim(my_map_4);
    clock_t end_naive_4 = clock();
    double elapsed_time_naive_4 = (double) (end_naive_4 - start_naive_4) / CLOCKS_PER_SEC;

    clock_t start_bh_4 = clock();
    struct maze bh_maze_4 = prim_bh(my_map_4);
    clock_t end_bh_4 = clock();
    double elapsed_time_bh_4 = (double) (end_bh_4 - start_bh_4) / CLOCKS_PER_SEC;

    /*We then free the alloc'd space to the map and maze structures*/
    free(my_map_4.edges);
    free(naive_maze_4.predecessors);
    free(bh_maze_4.predecessors);

    /*We evaluate the time for map_10_8_42.txt*/

    struct map my_map_10 = load("./data/map_10_8_42.txt");

    clock_t start_naive_10 = clock();
    struct maze naive_maze_10 = prim(my_map_10);
    clock_t end_naive_10 = clock();
    double elapsed_time_naive_10 = (double) (end_naive_10 - start_naive_10) / CLOCKS_PER_SEC;

    clock_t start_bh_10 = clock();
    struct maze bh_maze_10 = prim_bh(my_map_10);
    clock_t end_bh_10 = clock();
    double elapsed_time_bh_10 = (double) (end_bh_10 - start_bh_10) / CLOCKS_PER_SEC;

    /*We then free the alloc'd space to the map and maze structures*/
    free(my_map_10.edges);
    free(naive_maze_10.predecessors);
    free(bh_maze_10.predecessors);

    /*We evaluate the time for map_100_100_42.txt*/

    struct map my_map_100 = load("./data/map_100_100_42.txt");

    clock_t start_naive_100 = clock();
    struct maze naive_maze_100 = prim(my_map_100);
    clock_t end_naive_100 = clock();
    double elapsed_time_naive_100 = (double) (end_naive_100 - start_naive_100) / CLOCKS_PER_SEC;

    clock_t start_bh_100 = clock();
    struct maze bh_maze_100 = prim_bh(my_map_100);
    clock_t end_bh_100 = clock();
    double elapsed_time_bh_100 = (double) (end_bh_100 - start_bh_100) / CLOCKS_PER_SEC;

    /*We then free the alloc'd space to the map and maze structures*/
    free(my_map_100.edges);
    free(naive_maze_100.predecessors);
    free(bh_maze_100.predecessors);

    /*We evaluate the time for map_200_200_42.txt*/

    struct map my_map_200 = load("./data/map_200_200_42.txt");

    clock_t start_naive_200 = clock();
    struct maze naive_maze_200 = prim(my_map_200);
    clock_t end_naive_200 = clock();
    double elapsed_time_naive_200 = (double) (end_naive_200 - start_naive_200) / CLOCKS_PER_SEC;

    clock_t start_bh_200 = clock();
    struct maze bh_maze_200 = prim_bh(my_map_200);
    clock_t end_bh_200 = clock();
    double elapsed_time_bh_200 = (double) (end_bh_200 - start_bh_200) / CLOCKS_PER_SEC;

    /*We then free the alloc'd space to the map and maze structures*/
    free(my_map_200.edges);
    free(naive_maze_200.predecessors);
    free(bh_maze_200.predecessors);

    /*We evaluate the time for map_400_400_42.txt*/

    struct map my_map_400 = load("./data/map_400_400_42.txt");

    clock_t start_naive_400 = clock();
    struct maze naive_maze_400 = prim(my_map_400);
    clock_t end_naive_400 = clock();
    double elapsed_time_naive_400 = (double) (end_naive_400 - start_naive_400) / CLOCKS_PER_SEC;

    clock_t start_bh_400 = clock();
    struct maze bh_maze_400 = prim_bh(my_map_400);
    clock_t end_bh_400 = clock();
    double elapsed_time_bh_400 = (double) (end_bh_400 - start_bh_400) / CLOCKS_PER_SEC;

    /*We then free the alloc'd space to the map and maze structures*/
    free(my_map_400.edges);
    free(naive_maze_400.predecessors);
    free(bh_maze_400.predecessors);

    /*The program that writes to the file*/

    FILE *p_file = NULL;
    p_file = fopen("data_complexity_final.csv", "w");
    if (p_file == NULL) {
        fprintf(stderr, "Cannot write to file!\n");
        exit(EXIT_FAILURE);
    }

    fprintf(p_file, "%s, %f, %f\n", "./data/map_2_3_42.txt", elapsed_time_naive_2, elapsed_time_bh_2);
    fprintf(p_file, "%s, %f, %f\n", "./data/map_4_5_76.txt", elapsed_time_naive_4, elapsed_time_bh_4);
    fprintf(p_file, "%s, %f, %f\n", "./data/map_10_8_42.txt", elapsed_time_naive_10, elapsed_time_bh_10);
    fprintf(p_file, "%s, %f, %f\n", "./data/map_100_100_42.txt", elapsed_time_naive_100, elapsed_time_bh_100);
    fprintf(p_file, "%s, %f, %f\n", "./data/map_200_200_42.txt", elapsed_time_naive_200, elapsed_time_bh_200);
    fprintf(p_file, "%s, %f, %f\n", "./data/map_400_400_42.txt", elapsed_time_naive_400, elapsed_time_bh_400);

    fclose(p_file);
    p_file = NULL;
    return 0;
}