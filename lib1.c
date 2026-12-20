#include "contract.h"
#include "convert.h"

int GCF(int A, int B) {
    while (B) {
        int rem = A % B;
        A = B;
        B = rem;
    }
    return A;
}

char* translation(long x) {
    return convert(x, 2);
}
