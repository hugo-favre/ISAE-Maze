#ifndef HEAP_H
#define HEAP_H

struct node{
    int ID;
    int cost;
    struct node *left_child;
    struct node *right_child;
    struct node *parent;
};

struct heap{
    int number_of_nodes;
    struct node *root_node;
};

struct node_passport{

    /*The structure returned by the extract-min function, allowing us
    to see if the node has already been depiled and if not, 
    to look at its neighbors*/
    int ID;
    int cost;
};

struct binary{

    /*The binary structure is made of an int giving us the 
    number of bits of the int in binary and an array of 
    number_of_bits bits, represented in inverted order
    (for instance, 8 is 1000 but its array is {0,0,0,1})*/
    int number_of_bits;
    int *array_of_bits;
};

void print_binary(struct binary my_binary);

struct binary binary_form(int n);

struct node *find_father(struct heap *my_heap, int path);

struct node *child_with_lowest_cost(struct node *my_node);

struct node_passport extract_min(struct heap *my_heap);

struct heap *insert(struct heap *my_heap, int new_cost, int ID);

void deallocate_node(struct node *my_node);

#endif 