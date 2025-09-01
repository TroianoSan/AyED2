#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/*Extracts an array from a file */
unsigned int array_from_file(int array[],
           unsigned int max_size,
           const char *filepath);

/* Given a length and an array, prints it in stdout*/
void array_dump(int a[], unsigned int length);

