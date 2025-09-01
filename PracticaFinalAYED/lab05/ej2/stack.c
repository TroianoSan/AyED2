#include <stdlib.h>
#include <assert.h>
#include "stack.h"

struct _s_stack {
    stack_elem *elems;      // Arreglo de elementos
    unsigned int size;      // Cantidad de elementos en la pila
    unsigned int capacity;  // Capacidad actual del arreglo elems
};

stack stack_empty(){
    return NULL;
}

stack stack_push(stack s, stack_elem e){
    if(s==NULL){
        stack new = malloc(sizeof(stack));
        new->capacity = 2u;
        new->size = 0u;
        new->elems = realloc(new->elems, sizeof(int) * (new->capacity));
        s= new;
    }
    if(s->capacity == s->size){
        s->capacity = s->capacity * 2;
        s->elems = realloc(s->elems, sizeof(int)*(s->capacity));
    }
    s->size++;
    s->elems[s->size-1] = e;
    return s;
}

stack stack_pop(stack s){

    s->size--;
    return s;
}

unsigned int stack_size(stack s){
    return (s==NULL) ? 0 : s->size;
}

stack_elem stack_top(stack s){

    return s->elems[s->size-1];
}

bool stack_is_empty(stack s){
    return (s==NULL);
}

stack stack_destroy(stack s){
    free(s->elems);
    free(s);

    return NULL;
}

stack_elem *stack_to_array(stack s){
    if(stack_is_empty(s)){
        return NULL;
    }
    unsigned int u = stack_size(s);
    stack_elem *array = calloc(u, sizeof(stack_elem));

    for(unsigned int i=0u; i<u; u--){
        array[u-1] = s->elems[u-1];
    }

    return array;
}