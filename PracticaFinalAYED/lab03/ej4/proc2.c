#include <stdlib.h>
#include <stdio.h>

void absolute(int x, int *y) {
    if (x>=0){
        *y = x;
    }else {
        *y = -x;
    }
}

int main(void) {
    int b=-98;
    int *a=NULL;
    a=&b;

    absolute(b,a);

    printf("%d\n",*a);


    return EXIT_SUCCESS;
}

