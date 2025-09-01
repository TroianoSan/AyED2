#include <stdlib.h>
#include <assert.h>
#include "stack.h"

struct _s_stack {
    stack_elem *elems;      // Arreglo de elementos
    unsigned int size;      // Cantidad de elementos en la pila
    unsigned int capacity;  // Capacidad actual del arreglo elems
};

stack stack_empty(){
    stack s = malloc(sizeof(stack));
    s->elems = malloc(sizeof(stack_elem));
    s->size=0u;
    s->capacity=1u;

    return s;
}

stack stack_push(stack s, stack_elem e){
    if(s->capacity == s->size){
        s->capacity = s->capacity * 2;
        s->elems = realloc(s->elems, sizeof(stack_elem)*(s->capacity));
    }
    s->elems[s->size] = e;
    s->size++;
    return s;
}

stack stack_pop(stack s){
    assert(!stack_is_empty(s));
    s->size-= 1u;
    return s;
}

unsigned int stack_size(stack s){
    return (s==NULL) ? 0 : s->size;
}

stack_elem stack_top(stack s){
    assert(!stack_is_empty(s));
    return s->elems[s->size-1u];
}

bool stack_is_empty(stack s){
    return (s->size==0);
}

stack stack_destroy(stack s){
    free(s->elems);
    free(s);
    s = NULL;
    return s;
}

stack_elem *stack_to_array(stack s){
    if(stack_is_empty(s)){
        return NULL;
    }

    stack_elem *array = calloc(stack_size(s), sizeof(stack_elem));

    for(unsigned int i=0u; i<stack_size(s); i++){
        array[i] = s->elems[i];
    }

    return array;
}