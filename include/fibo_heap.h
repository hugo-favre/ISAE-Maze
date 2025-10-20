#ifndef FIBO_HEAP_H
#define FIBO_HEAP_H
#include <stdbool.h>

struct fib_node{
    int cost;
    int degree;
    struct fib_node *left;
    struct fib_node *right;
    struct fib_node *parent;
    struct fib_node *child;
    bool marked;
};

struct fib_heap{
    struct fib_node *min;
    int nb;
};

struct fib_node *create_node(int cost);

struct fib_heap *create_heap();

void insert(struct fib_heap *heap, int cost);

void fix_degree(struct fib_node **A, struct fib_node *current_node, struct fib_node *inter);

void consolidate(struct fib_heap *heap);

int extract_min(struct fib_heap *heap);

//struct fib_heap *decrease_cost(struct fib_heap *my_heap, struct fib_node *my_node);

#endif