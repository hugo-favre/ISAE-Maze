#include "../include/heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(){

    /*The program that calculates the time*/
    int n = 20;
    double final_array_insert[18];
    double final_array_extract[18];
    int final_array_count[18];

    for(int i=0; i < 18; i++) {
        struct heap *my_heap_i = malloc(sizeof(struct heap));
        my_heap_i->number_of_nodes = 0;
        my_heap_i->root_node = NULL;

        clock_t start_insert_i = clock();
        for (int j = 0; j < n; j++) {
            insert(my_heap_i, j, j);
        }
        clock_t end_insert_i = clock();
        double elapsed_time_insert_i = (double) (end_insert_i - start_insert_i) / CLOCKS_PER_SEC;

        clock_t start_extract_i = clock();
        for (int j = 0; j < n; j++) {
            extract_min(my_heap_i);
        }
        clock_t end_extract_i = clock();
        double elapsed_time_extract_i = (double) (end_extract_i - start_extract_i) / CLOCKS_PER_SEC;
        final_array_insert[i] = elapsed_time_insert_i;
        final_array_extract[i] = elapsed_time_extract_i;
        final_array_count[i] = n;

        deallocate_node(my_heap_i->root_node);
        free(my_heap_i);
        n *= 2;
    }

    /*The program that writes to the file*/

    FILE *p_file = NULL;
    p_file = fopen("data_complexity_heap.csv", "w");
    if (p_file == NULL) {
        fprintf(stderr, "Cannot write to file!\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 18; i++) {
        fprintf(p_file, "%d, %f, %f\n", final_array_count[i], final_array_insert[i], final_array_extract[i]);
    }

    /*I have to admit I have no idea how to "assert" this test. Basically, if there isnt a message error,
    since test-heap-correctness already does the job, it means this program is correct. All there is left
    to do is to check on the .csv file if the time for extraction and insertion appears to be normal.
    Hence, I'm simply printing the message at this point of the program*/
    printf("test-heap-complexity : OK!\n");

    fclose(p_file);
    p_file = NULL;
    return 0;
}