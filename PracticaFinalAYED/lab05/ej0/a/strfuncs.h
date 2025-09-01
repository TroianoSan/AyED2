#ifndef STRFUNCS_H
#define STRFUNCS_H
#include <stdio.h>

size_t string_length(const char *str);
/*Calcula la longitud de la cadena apuntada por str*/


char *string_filter(const char *str, char c);
/*Devuelve una nueva cadena en memoria dinamica que se obtiene
 tomando los caracteres de str distintos de c*/


#endif