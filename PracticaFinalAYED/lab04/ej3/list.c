#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "list.h"

struct _list{
    list_elem elem;
    list next;
};


list list_empty(void){
    list new = malloc(sizeof(struct _list));
    return new;
}// checked

list list_addl(list l, list_elem e){
    list new=list_empty();
    
    new->elem = e;
    new->next = l;
    l = new;

    return l;
} // checked

list list_addr(list l, list_elem e){
    list new=list_empty();
    
    new->elem = e;
    new->next = NULL;

    
    if(l==NULL){
        return new;
    }

    list aux=l;

    while (aux->next!=NULL){
        aux = aux->next;
    }

    aux->next = new;

    return l;
}// checked



bool list_is_empty(list l){
    return (l==NULL);
} // checked

list list_concat(list p, list i){
    list aux = p;

    if(list_is_empty(p)){
        return i;
    }
    if(list_is_empty(i)){
        return p;
    }

    while(aux->next != NULL){
        aux=aux->next;
    }
    aux->next = i;

    return p;
} //checked


list_elem list_index(list l, unsigned int length){
    list aux = malloc(sizeof(list));
    aux = l;

    if(length==0){
        return aux->elem;
    }

    assert((list_length(l)>length));

    for(unsigned int i=0u; i<length;i++){
        aux = aux->next;
    }

    return aux->elem;
} // checked

list list_take(list l, unsigned int i){
    unsigned int dejar=1u;
    list aux = malloc(sizeof(list));
    list aux2 = malloc(sizeof(list));
    aux = l;

    while (dejar<i){
        aux = aux->next;
        dejar++;
    }

    if (aux!=NULL){
        aux2 = aux;
        aux = aux->next;
        aux2->next = NULL;
    }

    while(aux != NULL){
        aux2 = aux;
        aux = aux->next;
        free(aux2);
        aux2 = NULL;
    }

    return l;
} // checked

list list_drop(list l, unsigned int i){
    assert(list_length(l) > i);
    list aux = NULL;

    unsigned int tirar=0u;

    while (tirar<i){
    aux = l;
    l = l->next;
    free(aux);
    tirar++;
    }

    return l;
} // checked

list list_copy(list l){
    list copy = list_empty();
    list aux = malloc(sizeof(list));
    
    aux = l;

    if(list_is_empty(l)){
        return NULL;
    }
    while(aux!=NULL){
        copy = list_addr(copy, aux->elem);
        aux = aux->next;
    }

    return copy;
} // checked

unsigned int list_length(list l){
    list aux = malloc(sizeof(list));
    aux = l;

    unsigned int result=0u;
    
    while(aux->next!=NULL){\
        aux = aux->next;
        result++;
    }

    return result;
} // checked

list list_tail(list l){
    list aux = malloc(sizeof(list));
    aux = l;
    l = l->next;
    free(aux);
    return l;
}


list_elem list_head(list l){
    assert(!list_is_empty(l));
    return l->elem;
}

void list_destroy(list l){
    list killer = NULL;
    if(list_is_empty(l)){
        free(l);
    }else {
        while (l!=NULL){
        killer = l;
        l = l->next;
        free(killer);
        }
    }
}