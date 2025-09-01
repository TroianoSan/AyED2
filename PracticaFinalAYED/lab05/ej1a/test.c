#include "stack.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int main(){

    stack s = stack_empty();

    stack_elem a = 2;
    stack_elem b = 6;

    s = stack_push(s,a);
    s = stack_push(s,b);

    unsigned int ssize = stack_size(s);
    printf("Size of S is %d , stack top is %d \n" , ssize, stack_top(s));

    stack_elem *array = stack_to_array(s);

    for(unsigned int i=0u; i<ssize; i++){
        printf("%d - " , array[i]);
    }
    free(array);
    s = stack_destroy(s);
    return 0;
}