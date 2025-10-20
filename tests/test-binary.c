#include "../include/heap.h"
#include <stdio.h>
#include <stdlib.h>

void print_binary(struct binary my_binary){
    printf("number of bits ; %d\n", my_binary.number_of_bits);
    for(int i=0; i < my_binary.number_of_bits; i++){
        printf("the bit number %d is %d\n", i, my_binary.array_of_bits[i]);
    } 
}

int main(){
    printf("the int taken is 5\n");
    struct binary binary_5 = binary_form(5);
    print_binary(binary_5);
    printf("\n");
    free(binary_5.array_of_bits);

    printf("the int taken is 23\n");
    struct binary binary_23 = binary_form(23);
    print_binary(binary_23);
    printf("\n");
    free(binary_23.array_of_bits);

    printf("the int taken is 198\n");
    struct binary binary_198 = binary_form(198);
    print_binary(binary_198);
    printf("\n");
    free(binary_198.array_of_bits);

}