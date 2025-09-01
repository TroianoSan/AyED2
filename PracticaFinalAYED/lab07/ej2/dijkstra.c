#include <assert.h>
#include <stdlib.h>

#include "cost.h"
#include "graph.h"
#include "mini_set.h"


cost_t *dijkstra(graph_t graph, vertex_t init) {
    cost_t *D = malloc(graph_max_vertexs(graph) *sizeof(cost_t));
    set C = set_empty();

    for(unsigned int i=0; i < graph_max_vertexs(graph); ++i){
        C = set_add(C, i);
    }
    C = set_elim(C, init);

    for(unsigned int i = 0; i < graph_max_vertexs(graph); ++i){
        D[i] = graph_get_cost(graph,init,i);
    }

    set auxset = set_empty();
    set auxset2 = set_empty();

    cost_t tsum;
    type_elem c;

    while(!set_is_empty(C)){
        c = set_get(C);
        auxset2 = set_add(auxset2, c);
        C = set_elim(C,c);
        while(!set_is_empty(C)){
            if (cost_le(D[c], D[set_get(C)])){

            }else{
                c = set_get(C);
            }
            auxset2= set_add(auxset2, set_get(C));
            C = set_elim(C, set_get(C));
        }
        C = auxset2;
        auxset2 = set_empty();

        C = set_elim(C,c);

        while (!set_is_empty(C)){
            tsum = cost_sum(D[c], graph_get_cost(graph,c,set_get(C)));
            if(cost_le(tsum, D[set_get(C)])){
                D[set_get(C)] = tsum;
            }
            auxset = set_add(auxset, set_get(C));
            C = set_elim(C, set_get(C));
        }
        C =auxset;
        auxset = set_empty();
    } 
    return D;
}
