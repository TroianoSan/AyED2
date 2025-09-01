#include "pair.h"

#include <stdio.h>
#include <stdlib.h>

struct s_pair_t {
    elem fst;
    elem snd;
};

pair_t pair_new(int x, int y){
    pair_t new=malloc(sizeof(struct s_pair_t));
    new->fst = x;
    new->snd = y;

}

elem pair_first(pair_t p){
    return p->fst;
}

elem pair_second(pair_t p){
    return p->snd;
}

pair_t pair_swapped(pair_t p){
    pair_t new = NULL;
    new = pair_new(p->snd, p->fst);
    return new;
}

pair_t pair_destroy(pair_t p){
    p->fst=0;
    p->snd=0;
    free(p);
    p=NULL;
    return p;
}
