#include <stdlib.h>
#include <stdio.h>

void absolute(int x, int y) {
    if (x>=0){
        y=x;
    }else{
        y=-x;
    }
}

int main(void) {
    int a=0,b=-98;

    absolute(b,a);

    printf("%d\n",a);



    return EXIT_SUCCESS;
}

