#include "../include/heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int main(){

    /*In this test, we create a brand new heap, fill it
    with 10 values and then extract them one by one, to make sure
    we get them in the right order.*/
    /*Originally, the objective was to fill it with 50 values in growing 
    order, but this test I find more precise and helped me point out
    errors the other test wouldnt*/
    
    struct heap *my_heap = malloc(sizeof(struct heap));
    my_heap->number_of_nodes = 0;
    my_heap->root_node = NULL;
    int values[10]={9,10,3,6,4,2,8,7,5,1};

    for(int i=0; i < 10; i++){
        my_heap = insert(my_heap, values[i], i);
        if(i < 2){
            assert(my_heap->root_node->cost == 9 && my_heap->root_node->ID == 0);
        }
        else if(i < 5){
            assert(my_heap->root_node->cost == 3 && my_heap->root_node->ID == 2);
        }
        else if(i < 9){
            assert(my_heap->root_node->cost == 2 && my_heap->root_node->ID == 5);
        }
        else{
            assert(my_heap->root_node->cost == 1 && my_heap->root_node->ID == 9);
        }
    }

    for(int i=1; i <= 10; i++){
        struct node_passport my_passport = extract_min(my_heap);
        assert(my_passport.cost == i);
    }

    /*At this point, every node has been inserted and extracted in the right order.
    We can then simply print a message saying so*/
    printf("test-heap-correctness : OK!\n");

    /*We then free the structure*/
    deallocate_node(my_heap->root_node);
    free(my_heap);
}
