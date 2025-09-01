#ifndef LIST_H
#define LIST_H
#include <stdbool.h>
#include <assert.h>

typedef struct _list * list;
typedef float list_elem;

/*Crea una lista vacia */
list list_empty(void);
/* Agrega el elemento e al comienzo de la lista*/
list list_addl(list l, list_elem e);
/*Libera memoria en caso que sea necesario*/
void list_destroy(list l);
/* Devuelve True si l es vacia*/
bool list_is_empty(list l);
/*Elimina el primer elemento de l*/
list list_tail(list l);
/* Agrega el elemento e al final de la lista*/
list list_addr(list l, list_elem e);
/*Devuelve la longitud de la lista l*/
unsigned int list_length(list l);
/* Concatena la lista l con la lista c*/
list list_concat(list l, list c);
/* Devuelve el elemento que se encuentra en la posicion i en la lista l*/
list_elem list_index(list l, unsigned int length);
/* Deja en l los primeros length elementos, elimina los siguientes*/
list list_take(list l, unsigned int i);
/*Elimina los primeros i elementos, deja los siguientes*/
list list_drop(list l, unsigned int i);
/*copia la lista l*/
list list_copy(list l);

list_elem list_head(list l);
#endif