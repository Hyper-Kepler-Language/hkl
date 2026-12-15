/* A C program linked with two static libraries built by hklc, `first` and `second`.
   Each carries the runtime and the standard library of hkl, with the same names
   inside; only their exports are seen from outside, so they do not clash. */

#include <stdio.h>
#include "first.h"
#include "second.h"

int main(void) {
    int64_t a;
    int64_t b;
    int64_t c;
    fflush(stdout);
    a = first_work(1);
    b = second_work(2);
    c = first_work(3);
    printf("results: %lld %lld %lld\n", (long long)a, (long long)b, (long long)c);
    return 0;
}
