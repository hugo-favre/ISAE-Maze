#include "../include/fibo_heap.h"
#include <stdio.h>
#include <assert.h>

int main() {
    struct fib_heap *my_heap = create_heap();

    // Inserting keys into the Fibonacci Heap
    insert(my_heap, 5);
    insert(my_heap, 10);
    //insert(my_heap, 3);
    //insert(my_heap, 7);

    // Extracting minimum key from the Fibonacci Heap
    printf("Minimum key extracted: %d\n", extract_min(my_heap));
    // Decreasing the key of a node
    //decreaseKey(fibHeap, fibHeap->min->right, 2);

    // Extracting minimum key after key reduction
    //printf("Minimum key extracted after reduction: %d\n", extractMin(fibHeap));

    return 0;
}