#include <stdlib.h>
#include <assert.h>
#include "stack.h"
 
struct _s_stack{
    stack_elem elem;
    stack next;
}s_stack;

stack stack_empty(){
    return NULL; 
}


stack stack_push(stack s, stack_elem e){
    stack new = malloc(sizeof(stack));
    new->elem = e;
    new->next = s;
    s = new;

    return s;
}

stack stack_pop(stack s){
    stack aux=s;

    s = s->next;
    free(aux);

    return s;
}

unsigned int stack_size(stack s){
    //assert(!stack_is_empty(s));
    unsigned int size=0u;
    stack aux = s;

    while(aux!= NULL){
        aux = aux->next;
        size++;
    }
    return (size);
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

    unsigned int u = stack_size(s);
    stack_elem *array = calloc(u, sizeof(stack_elem));
    stack aux = s;

    for(unsigned int i=0u; i<u; u--){
        array[u-1] = aux->elem;
        aux = aux->next;
    }
    free(aux);
    return array;
}

stack stack_destroy(stack s){
    stack kill = NULL;

    while (s!=NULL){
        kill = s;
        s = s->next;
        free(kill);
        kill = NULL;
    }
    free(s);
    assert(s==NULL);
    return NULL;
}
