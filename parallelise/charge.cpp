#include <stdlib.h>
#include <stdio.h>
#include <math.h>

void charge_c(int me, int n, int np, int *iBeg, int *iEnd) {
    int q = n / np; 
    int r = n % np;

    if (me < r) {
        *iBeg = me * (q + 1);
        *iEnd = *iBeg + q;
    } else {
        *iBeg = me * q + r;
        *iEnd = *iBeg + q - 1;
    }
}