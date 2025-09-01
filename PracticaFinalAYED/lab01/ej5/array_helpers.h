#ifndef ARRAY_HELPERS_H
#define ARRAY_HELPERS_H
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "mybool.h"
/*Extracts an array from a file */
unsigned int array_from_file(int array[],
           unsigned int max_size,
           const char *filepath);

/* Given a length and an array, prints it in stdout*/
void array_dump(int a[], unsigned int length);

/*Checks if the array is sorted*/

mybool array_is_sorted(int a[], unsigned int length);

#endif
