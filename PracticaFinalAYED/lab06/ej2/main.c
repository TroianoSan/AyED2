#include "string.h"




int main(){
    char *word1 = "Hola";
    char *word2 = "Hola";

    string a = string_create(word1);
    string b = string_create(word2);
    string c = string_create("Hola,como");

    if (string_eq(a,b) && string_length(a) == string_length(b));
        printf("Son iguales\n");


    if(string_less(c,b)){
        printf("c va alfabeticamente antes que b\n");
    }else{
        printf("b va alfabeticamente antes que c\n");
    }

}