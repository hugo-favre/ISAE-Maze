#include "../include/fibo_heap.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <math.h>

struct fib_node *create_node(int cost) {
    struct fib_node *my_node = malloc(sizeof(struct fib_node));
    my_node->cost = cost;
    my_node->degree = 0;
    my_node->parent = NULL;
    my_node->child = NULL;
    my_node->left = my_node;
    my_node->right = my_node;
    my_node->marked = false;
    return my_node;
}

struct fib_heap *create_heap() {
    struct fib_heap *my_heap = malloc(sizeof(struct fib_heap));
    my_heap->min = NULL;
    my_heap->nb = 0;
    return my_heap;
}

void insert(struct fib_heap *heap, int cost) {
    struct fib_node *my_node = create_node(cost);
    if (heap->min == NULL) {
        heap->min = my_node;
    } else {
        my_node->left = heap->min->left;
        my_node->right = heap->min;
        heap->min->left->right = my_node;
        heap->min->left = my_node;
        if (cost < heap->min->cost) {
            heap->min = my_node;
        }
    }
    heap->nb++;
}

void fix_degree(struct fib_node **A, struct fib_node *current_node, struct fib_node *inter){
    if(A[current_node->degree] == NULL){
        A[current_node->degree] = current_node;
    }
    else{
        struct fib_node *temp = A[current_node->degree];
        if(temp->cost < current_node->cost){
            current_node->left->right = current_node->right;
            current_node->right->left = current_node->left;

            current_node->parent = temp;
            current_node->right = temp->child;
            current_node->left = temp->child->left;
            temp->child->left->right = current_node;
            temp->child->left = current_node;

            temp->degree++;
            inter = temp;
            fix_degree(A, temp, inter);
        }

        else{
            temp->left->right = temp->right;
            temp->right->left = temp->left;

            temp->parent = current_node;
            temp->right = current_node->child;
            temp->left = current_node->child->left;
            current_node->child->left->right = temp;
            current_node->child->left = temp;

            current_node->degree++;
            inter = current_node;
            fix_degree(A, current_node, inter);
        }
        A[current_node->degree] = NULL;
    }
}

void consolidate(struct fib_heap *heap) {
    int max_degree = (int)(log(heap->nb) / log(1.618)); // Golden ratio (1.618) approximation for logarithm base
    struct fib_node *A[max_degree];
    for (int i = 0; i < max_degree; i++) {
        A[i] = NULL;
    }

    struct fib_node *current_node = heap->min;
    A[current_node->degree]=current_node;
    current_node = current_node->right;
    struct fib_node *inter = current_node;

    while(inter != heap->min){
        fix_degree(A, current_node);
    }

    heap->min = NULL;
    int ref = INT_MAX;
    for(int i=0; i<max_degree; i++){
        if(A[i] != NULL && A[i]->cost < ref){
            ref = A[i]->cost;
            heap->min = A[i];
        }
    }
}

int extract_min(struct fib_heap *heap) {
    struct fib_node *min_node = heap->min;
    struct fib_node *child = min_node->child;
    if (child != NULL) {
        struct fib_node *temp = child;

        temp->parent = NULL;
        min_node->left->right = temp;
        temp->left = min_node->left;
        min_node->left = temp;
        temp->right = min_node;

        temp = temp->right;
        while (temp != child){
            temp->parent = NULL;
            temp = temp->right;
            min_node->left->right = temp;
            temp->left = min_node->left;
            min_node->left = temp;
            temp->right = min_node;

        min_node->left->right = min_node->right;
        min_node->right->left = min_node->left;
        consolidate(heap);
    }
    min_node->left->right = min_node->right;
    min_node->right->left = min_node->left;

    if (min_node == min_node->right) {
        heap->min = NULL;
    } 
    if (min_node != min_node->right) {
        int ref = min_node->right->cost;
        struct fib_node *new_temp = min_node->right;
        while(new_temp != min_node){
            if(new_temp->cost < ref){
                ref = new_temp->cost;
            }
            new_temp = new_temp->right;
        }
    }

    int min = min_node->cost;
    free(min_node);
    heap->nb--;
    return min;
}