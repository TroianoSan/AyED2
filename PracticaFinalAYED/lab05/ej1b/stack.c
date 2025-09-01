#include <stdlib.h>
#include <assert.h>
#include "stack.h"
#include <stdio.h>
 
struct _s_stack{
    stack_elem elem;
    stack next;
    unsigned int size;
}s_stack;

stack stack_empty(){
    return NULL; 
}


stack stack_push(stack s, stack_elem e){
    stack new = malloc(sizeof(s_stack));
    new->elem = e;
    if(s==NULL){
        new->size = 1u;
    } else {
        new->size = s->size + 1u;
    }
    new->next = s;
    s = new;
    return s;
}

stack stack_pop(stack s){
    stack p=s;
    s = s->next;
    free(p);
    return s;
}

unsigned int stack_size(stack s){
    return s->size;
}


stack_elem stack_top(stack s){
    assert(!stack_is_empty(s));
    return s->elem;
}

bool stack_is_empty(stack s){
    return (s==NULL);
}

stack_elem *stack_to_array(stack s){
    if(stack_is_empty(s)){
        return NULL;
    }

    unsigned int u= s->size;
    printf("\n %d \n", u);
    stack_elem *array = calloc(u, sizeof(stack_elem));
    stack aux = s;

    for(unsigned int i=0u; i<u; u--){
        array[u-1] = aux->elem;
        aux = aux->next;
    }
    
    return array;
}

stack stack_destroy(stack s){
    stack kill = NULL;
    if(s==NULL){
        free(s);
    }
    while (s!=NULL){
        kill = s;
        s = s->next;
        free(kill);
        kill = NULL;
    }
    assert(s==NULL);
    return s;
}
