#include <stdlib.h>
#include <stdio.h>

#include "extract.h"

#define MAX_SIZE 1000

static void dump(char a[], unsigned int length) {
    printf("\"");
    for (unsigned int j=0u; j < length; j++) {
        printf("%c", a[j]);
    }
    printf("\"");
    printf("\n\n");
}

char *parse_filepath(int argc, char *argv[]) {
    /* Parse the filepath given by command line argument. */
    char *result = NULL;

    if (argc < 2) {
        exit(EXIT_FAILURE);
    }

    result = argv[1];

    return result;
}


int main(int argc, char *argv[]) {

    char *filepath = NULL;
    filepath = parse_filepath(argc, argv);

    unsigned int indexes[MAX_SIZE];
    char letters[MAX_SIZE];
    char sorted[MAX_SIZE];
    unsigned int length=0; 

    length = data_from_file(filepath, indexes, letters, MAX_SIZE);
    
    unsigned int j=0;
    while (j<length)
    {
        for(unsigned int i=0; i<length;i++){
            if(indexes[i] == j){
                sorted[j] = letters[i];
                j++;
            }
        }
    }

    dump(sorted, length);

    return EXIT_SUCCESS;
}

