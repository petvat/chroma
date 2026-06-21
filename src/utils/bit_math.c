#include "bit_math.h"


int rotl(int a, int w, int k) {
    int mask = (1 << w) - 1; // E.g. 1024 - 1 = 1023 = 00..11
    k %= w;                  
    if (k == 0)
        return a & mask;
    return ((a << k) | (a >> (w - k))) & mask;
}

int popcount(int a) {
    int c = 0;
    for (int i = 0; i < 12; i++) {
        c += (a & 1);
        a >>= 1;
    }
    return c;
}
