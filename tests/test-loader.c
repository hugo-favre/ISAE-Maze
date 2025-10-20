#include "../include/loader.h"
#include "../include/map.h"
#include <stdlib.h>

int main(int argc, char *argv[]){
    /*We provide here a first test, by asking a 
    file and printing the map it builds.*/
    
    struct map my_map = load(argv[1]);
    print_my_map(my_map);

    /*We finally free the malloc'd space for
    the edges structure*/
    free(my_map.edges);

    return 0;
}