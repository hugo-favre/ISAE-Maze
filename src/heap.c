#include "../include/heap.h"
#include <stdbool.h>
#include <math.h>
#include <stdlib.h>

struct binary binary_form(int n){

    /*We create a first intermediate function in which we 
    return the binary form of an int, useful for future algorithms*/
    int ref = n;
    int count = 1;
    while(ref/2 > 0){
        ref = ref/2;
        count++;
    }

    /*We initialize the binary structure and we malloc the 
    array with the size previously found*/
    struct binary my_binary;
    my_binary.number_of_bits = count;
    my_binary.array_of_bits = malloc(count*sizeof(int));
    int second_ref = n;

    for(int i=0; i < count; i++){

       /*This loop aims at modifying the array with the value 
       of the ith bit, so it will be an inverted array*/ 
        my_binary.array_of_bits[i] = second_ref % 2;
        second_ref = second_ref / 2;
    }
    return my_binary;
}

struct node *child_with_lowest_cost(struct node *my_node){
    
    /*The most basic algorithm, used to determine the child
    to be exchanged with if needed in the extract_min algorithm*/
    struct node *child_to_be_returned;
    if(my_node->left_child == NULL && my_node->right_child == NULL){
        child_to_be_returned = NULL;
    }
    else if(my_node->left_child == NULL){
        child_to_be_returned = my_node->right_child;
    }
    else if(my_node->right_child == NULL){
        child_to_be_returned = my_node->left_child;
    }
    else if((my_node->left_child)->cost < (my_node->right_child)->cost){
        child_to_be_returned = my_node->left_child;
    }
    else if((my_node->left_child)->cost > (my_node->right_child)->cost){
        child_to_be_returned = my_node->right_child;
    }
    else if((my_node->left_child)->cost == (my_node->right_child)->cost && (my_node->left_child)->ID < (my_node->right_child)->ID){
        child_to_be_returned = my_node->left_child;
    }
    else{
        child_to_be_returned = my_node->right_child;
    }
    return child_to_be_returned;
}


struct node *find_father(struct heap *my_heap, int path){

    /*This function aims at finding the father node when given the
    path to a node*/

    /*We first initialize a pointer that will eventually point
    to the father node, first pointing to the root node.
    This pointer will "go down" the heap, using the binary form
    of node.*/

    struct node *p_father_node;
    if(path == 1 || path == 0){
        p_father_node = NULL;
    }
    else{
        p_father_node = my_heap->root_node;
        struct binary node_binary = binary_form(path);
        int nb = node_binary.number_of_bits;
    
        for(int i=nb -2; i > 0; i--){

            /*The loop goes through the binary form of the int node,
            excluding the last bit, not needed for the algorithm*/
            if((node_binary.array_of_bits)[i] == 0){
                p_father_node = p_father_node->left_child;
            }
            else{
                p_father_node = p_father_node->right_child;
            }
        }
        free(node_binary.array_of_bits);
    }
    return p_father_node;
}

struct node_passport extract_min(struct heap *my_heap){

    /*This function aims at returning the minimum cost of the heap and the 
    ID of the root node, which is quite easy with the heap properties. 
    Most of the work consists in making sure the heap taken as a parameter 
    remains a heap, even after extracting the node of min_cost.*/

    /*First, we initialize the changes made to the heap,
    like its number of nodes, and we extract the needed value.*/
    int n = my_heap->number_of_nodes;
    struct node_passport my_passport;
    my_passport.cost = (my_heap->root_node)->cost;
    my_passport.ID = (my_heap->root_node)->ID;

    if(n == 1){
        my_heap = NULL; 
    }

    /*Then, we delete The last node and modify the cost 
    of the first one. To do so, we simply look for the
    final node and its parent. We then delete the left or 
    right child of the parent, depending on the situation.*/
    else{
        struct node *parent = find_father(my_heap, n);
        if(parent->right_child == NULL){

            /*If the parent of final node doesnt have a "real" 
            right child, it means the final node is its left child*/
            (my_heap->root_node)->cost = (parent->left_child)->cost;
            (my_heap->root_node)->ID = (parent->left_child)->ID;
            deallocate_node(parent->left_child);
            parent->left_child = NULL;
        }
        else{

            /*Else, the right child is the final node.*/
            (my_heap->root_node)->cost = (parent->right_child)->cost;
            (my_heap->root_node)->ID = (parent->right_child)->ID;
            deallocate_node(parent->right_child);
            parent->right_child = NULL;
        }

        /*Now, we make the root node cost the final cost, 
        and we compare it to the childs costs to get back
        to a heap structure.*/

        struct node *current_node = my_heap->root_node;
        struct node *child_exchange = child_with_lowest_cost(current_node);

        while(child_exchange != NULL && current_node->cost > child_exchange->cost){
            int cost_ref = current_node->cost;
            current_node->cost = child_exchange->cost;
            child_exchange->cost = cost_ref;

            int ID_ref = current_node->ID;
            current_node->ID = child_exchange->ID;
            child_exchange->ID = ID_ref;

            struct node *inter_node = child_with_lowest_cost(child_exchange);
            current_node = child_exchange;
            child_exchange = inter_node;
        }
        my_heap->number_of_nodes = n-1;
    }
    return my_passport;
}

struct heap *insert(struct heap *my_heap, int new_cost, int ID){

    /*This function inserts a new node in a pre-existing heap,
    by first inserting it in last place and then putting it at 
    the right one*/

    if(my_heap->root_node == NULL){
        struct node *new_node = malloc(sizeof(struct node));
        new_node->ID = ID;
        new_node->cost = new_cost;
        new_node->left_child = NULL;
        new_node->right_child = NULL;
        new_node->parent = NULL;

        my_heap->number_of_nodes = 1;
        my_heap->root_node = new_node;

    }

    else{

        int n = my_heap->number_of_nodes;
        my_heap->number_of_nodes = n +1;

        /*We create a new node*/
        struct node *new_node = malloc(sizeof(struct node));
        new_node->ID = ID;
        new_node->cost = new_cost;
        new_node->left_child = NULL;
        new_node->right_child = NULL;
        new_node->parent = find_father(my_heap, n +1);

        /*We modify the parents left or right child, according
        to the situation*/
        struct binary my_binary = binary_form(n +1);
        if((my_binary.array_of_bits)[0] == 0){
            (new_node->parent)->left_child = new_node;
        }
        else{
            (new_node->parent)->right_child = new_node;
        }
        free(my_binary.array_of_bits);

        /*We then get into the loop, in order to place the node 
        at the right location*/
        struct node *current_node = new_node;
        struct node *parent = current_node->parent;

        while(parent != NULL && parent->cost > current_node->cost){

            /*If we enter the loop, then it means the current node and
            its parent need to be inverted. An intuitive way is to 
            simply exchange their cost and ID.*/
            int cost_ref = parent->cost;
            parent->cost = current_node->cost;
            current_node->cost = cost_ref;

            int ID_ref = parent->ID;
            parent->ID = current_node->ID;
            current_node->ID = ID_ref;

            /*In order to continue (or not) the loop, the current node
            and parent are modified*/
            current_node = parent;
            parent = parent->parent;
        }
    }
    return my_heap;

}

void deallocate_node(struct node *my_node){
    if(my_node == NULL){
        free(my_node);
        
    }
    else{
        deallocate_node(my_node->left_child);
        deallocate_node(my_node->right_child);
        free(my_node);
    }
}