/* First, the standard lib includes, alphabetically ordered */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/* Maximum allowed length of the array */
#define MAX_SIZE 100000

void print_help(char *program_name) {
    /* Print the usage help of this program. */
    printf("Usage: %s <input file path>\n\n"
           "Loads an array given in a file in disk and prints it on the screen."
           "\n\n"
           "The input file must have the following format:\n"
           " * The first line must contain only a positive integer,"
           " which is the length of the array.\n"
           " * The second line must contain the members of the array"
           " separated by one or more spaces. Each member must be an integer."
           "\n\n"
           "In other words, the file format is:\n"
           "<amount of array elements>\n"
           "<array elem 1> <array elem 2> ... <array elem N>\n\n",
           program_name);
}

char *parse_filepath(int argc, char *argv[]) {
    /* Parse the filepath given by command line argument. */
    char *result = NULL;
    // Program takes exactly two arguments
    // (the program's name itself and the input-filepath)
    bool valid_args_count = (argc == 2);

    if (!valid_args_count) {
        print_help(argv[0]);
        exit(EXIT_FAILURE);
    }

    result = argv[1];

    return result;
}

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


int main(int argc, char *argv[]) {

    unsigned int length;
    unsigned int i=0;
    int res;
    /*asking the user for the array size*/
    printf("Enter the size of the array\n");
    res = fscanf(stdin, "%u", &length);
    if(res != 1){
        printf("Invalid array");
        exit(EXIT_FAILURE);
    }
    
    int a[length];
    /*asking the user for the elements of the array*/
    while (i<length)
    {
        printf("Ingrese el elemento nro %d\n", i);
        fscanf(stdin, "%d", &a[i]);
        i++;
    }
    
    /*dumping the array*/
    array_dump(a, length);
    
    return EXIT_SUCCESS;
}
