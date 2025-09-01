/*
  @file sort.c
  @brief sort functions implementation
*/

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include "helpers.h"
#include "sort.h"
#include "player.h"

void swap(player_t array[],unsigned int a, unsigned int b){
    player_t aux = array[a];
    array[a] = array[b];
    array[b] = aux;
}

bool goes_before(player_t x, player_t y){
    bool result = true;
    if(x->rank > y->rank){
        result = false;
    }
    return result;
}

bool array_is_sorted(player_t atp[], unsigned int length) {
    unsigned int i = 1u;
    while (i < length && goes_before(atp[i - 1u], atp[i])) {
        i++;
    }
    return (i == length);
}

void sort(player_t a[], unsigned int length) {
    quick_sort(a, length);
}

static unsigned int partition(player_t a[], unsigned int izq, unsigned int der) {
    player_t ppiv = a[der]; //a[j]
    unsigned int i = (izq-1);
    for (unsigned int j=izq; j<der;j++){
        if (goes_before(a[j], ppiv)){
            i++;
            swap(a, i, j);
        }
    }
    swap(a,(i+1), der);
    return (i+1);
}

static void quick_sort_rec(player_t a[], unsigned int izq, unsigned int der) {
    unsigned int ppiv=0;
    if (der>izq){
        ppiv = partition(a,izq,der);
        if(ppiv>0){
        quick_sort_rec(a,izq,ppiv-1);
        }
        quick_sort_rec(a,ppiv+1,der);
    }
}


void quick_sort(player_t a[], unsigned int length) {
    quick_sort_rec(a, 0, (length == 0) ? 0 : length - 1);
}
