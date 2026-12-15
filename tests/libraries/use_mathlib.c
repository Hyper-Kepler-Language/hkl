/* A C program that calls the library `mathlib`, built by hklc, through the header
   that hklc writes for it. It is linked with the library, static or dynamic. */

#include <stdio.h>
#include "mathlib.h"

static int32_t twice(int32_t value) {
    return value * 2;
}

int main(void) {
    Point point = { 3.0, 4.0 };
    Tally *tally;
    printf("triple(14) = %d\n", (int)triple(14));
    printf("mathlib_add_base(5) = %lld\n", (long long)mathlib_add_base(5));
    printf("sides(Shape_Square) = %d, sides(Shape_Triangle) = %d, sides(9) = %d\n", (int)sides(Shape_Square), (int)sides(Shape_Triangle), (int)sides(9));
    printf("shape_with(3) = %d\n", (int)shape_with(3));
    printf("length_squared = %.1f\n", length_squared(&point));
    printf("apply(twice, 21) = %d\n", (int)apply(twice, 21));
    count_calls();
    printf("count_calls() = %lld\n", (long long)count_calls());
    printf("sum_of_squares(100) = %lld\n", (long long)sum_of_squares(100));
    tally = tally_new();
    tally_add(tally, 1);
    tally_add(tally, 2);
    printf("tally_add = %lld\n", (long long)tally_add(tally, 3));
    tally_free(tally);
    fflush(stdout);
    greet(3);
    printf("done\n");
    return 0;
}
