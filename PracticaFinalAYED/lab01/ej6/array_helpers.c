#include <stdbool.h>

#include "array_helpers.h"


unsigned int array_from_file(int array[],
           unsigned int max_size,
           const char *filepath) {
    FILE *file = NULL; 
    file = fopen(filepath, "r");

    if(file == NULL){
        printf("No file");
        exit(EXIT_FAILURE);
    }

    unsigned int size = 0u;
    unsigned int i=0u;
    int res = 0;
    res = fscanf(file, " %u ", &size);
    if (res != 1) {
        fprintf(stderr, "Invalid array");
        exit(EXIT_FAILURE);
    }
    if(size> max_size){
        fprintf(stderr, "Allowed size is %d" ,max_size);
        exit(EXIT_FAILURE);
    }
    while(i<size){
        res = fscanf(file, " %d ", &(array[i]));
        if(res != 1){
            printf("Invalid array");
            exit(EXIT_FAILURE);
        }
        ++i;
    }
    fclose(file);
    return size;
}

void array_dump(int a[], unsigned int length) {
    
    printf("[");
    for(unsigned int i=0; i<length ; i++){
        if((i+1) == length){
            printf("%d", a[i]);    
        } else {
            printf("%d,", a[i]);
        }
    }
    printf("]\n");

}

bool array_is_sorted(int a[], unsigned int length){
    bool is_sorted = true;

    for(unsigned int i=0;i<length-1;i++){
        if(a[i] > a[i+1])
            is_sorted = false;
    }
    return is_sorted;
}

void array_swap(int a[], unsigned int i, unsigned int j){
    int aux = a[i];
    a[i] = a[j];
    a[j] = aux;

}