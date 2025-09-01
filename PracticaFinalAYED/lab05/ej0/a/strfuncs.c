#include "strfuncs.h"

#include <stdlib.h>

size_t string_length(const char *str){
    size_t length=0;

    while(*str != '\0'){
        str++;
        length++;
    }
    return length;
}

char *string_filter(const char *str, char c){
    char *filtered=malloc(sizeof(char) * (string_length(str)));
    unsigned int p=0u;
    for(unsigned int i=0u; i<string_length(str); i++){
        if(str[i] != c)
            filtered[p++] = str[i];
    }
    return filtered;
}
