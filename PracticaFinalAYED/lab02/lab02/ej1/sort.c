#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <assert.h>

#include "array_helpers.h"
#include "sort_helpers.h"
#include "sort.h"


static void insert(int a[], unsigned int i) {
    unsigned int intaux=i;

    while ( intaux > 0 && goes_before(a[intaux], a[intaux-1])){
        swap(a,intaux-1,intaux);
        intaux--;
    }
}

void insertion_sort(int a[], unsigned int length) {
    for (unsigned int i = 1u; i < length; ++i) {
        assert(array_is_sorted(a,i));
        insert(a, i);
    }
}
/*Goes before swapea el elemento actual con el anterior si el elemento actual es menor*/

