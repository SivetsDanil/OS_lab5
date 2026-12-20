#include "contract.h"
#include "convert.h"

int GCF(int A, int B) {
    int d = A < B ? A : B;
    while (A % d || B % d) d--;
    return d;
}

char* translation(long x) {
    return convert(x, 3);
}
