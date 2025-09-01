#include "extract.h"
#include <stdio.h>

unsigned int data_from_file(const char *path,
unsigned int indexes[],
char letters[],
unsigned int max_size){
    FILE *file = NULL; 
    file = fopen(path, "r");
    unsigned int length =0;

    while (!feof(file)&& length < max_size)
    {
        fscanf(file, "%u", &indexes[length]);
        fscanf(file, "\n \'%c\'\n", &letters[length]);
        length++;
    }
    fclose(file);
    return length;
}



