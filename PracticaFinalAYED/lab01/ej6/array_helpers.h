#ifndef ARRAY_HELPERS_H
#define ARRAY_HELPERS_H

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
/*Extracts an array from a file */
unsigned int array_from_file(int array[],
           unsigned int max_size,
           const char *filepath);

/* Given a length and an array, prints it in stdout*/
void array_dump(int a[], unsigned int length);

/*Checks if the array is sorted*/

bool array_is_sorted(int a[], unsigned int length);

/* Swaps two elements of an array*/

void array_swap(int a[], unsigned int i, unsigned int j);

#endif
