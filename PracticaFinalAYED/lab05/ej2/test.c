#include <stdio.h>
#include <stdlib.h>

#include "stack.h"


int main(){
    stack s=stack_empty();
    stack_elem b = 6;

    s = stack_push(s,b);
    s = stack_push(s,b+2);
    s = stack_push(s,b-4);
    s = stack_push(s,b-2);
    printf("%d \n", stack_top(s));

    int *array = stack_to_array(s);
    printf("[");
    for(unsigned int i=0u; i<stack_size(s);i++){
        printf(" - %d - ", array[i]);
    }
    printf("]");
    s = stack_destroy(s);
    free(array);
    return 0;
}
