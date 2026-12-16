/* A C program that calls the library `mathlib`, built by hklc, through the header
   that hklc writes for it. It is linked with the library, static or dynamic. */

#include <stddef.h>
#include <stdio.h>
#include "mathlib.h"

static int32_t twice(int32_t value) {
    return value * 2;
}

int main(void) {
    Point point = { 3.0, 4.0 };
    Point other = { 5.0, -2.0 };
    Size size = { 1.5f, 2.0f };
    Point middle;
    Tally *tally;
    printf("triple(14) = %d\n", (int)triple(14));
    printf("mathlib_add_base(5) = %lld\n", (long long)mathlib_add_base(5));
    printf("sides(Shape_Square) = %d, sides(Shape_Triangle) = %d, sides(9) = %d\n", (int)sides(Shape_Square), (int)sides(Shape_Triangle), (int)sides(9));
    printf("shape_with(3) = %d\n", (int)shape_with(3));
    printf("length_squared = %.1f\n", length_squared(&point));
    printf("apply(twice, 21) = %d\n", (int)apply(twice, 21));
    middle = midpoint(point, other);
    size = mathlib_scaled(size, 4.0f);
    printf("midpoint = %.1f %.1f, mathlib_scaled = %.1f %.1f, is_even(6) = %d, is_even(7) = %d\n", middle.x, middle.y, size.width, size.height, (int)is_even(6), (int)is_even(7));
    count_calls();
    printf("count_calls() = %lld\n", (long long)count_calls());
    printf("sum_of_squares(100) = %lld\n", (long long)sum_of_squares(100));
    tally = tally_new();
    tally_add(tally, 1);
    tally_add(tally, 2);
    printf("tally_add = %lld\n", (long long)tally_add(tally, 3));
    tally_free(tally);
    {
        /* Packed and aligned structs: C lays them out as hkl does. */
        long long c[10];
        int i;
        int same = 1;
        Record record = { 1, 100, 2 };
        Both both;
        c[0] = (long long)sizeof(Record);
        c[1] = (long long)_Alignof(Record);
        c[2] = (long long)offsetof(Record, size);
        c[3] = (long long)offsetof(Record, kind);
        c[4] = (long long)sizeof(Block);
        c[5] = (long long)_Alignof(Block);
        c[6] = (long long)sizeof(Both);
        c[7] = (long long)_Alignof(Both);
        c[8] = (long long)offsetof(Both, b);
        c[9] = (long long)offsetof(Both, pair);
        for (i = 0; i < 10; i++) {
            if (c[i] != (long long)layout_fact(i)) {
                printf("layout %d: C %lld, hkl %lld\n", i, c[i], (long long)layout_fact(i));
                same = 0;
            }
        }
        printf("layouts agree: %s (Record %lld, Block %lld aligned to %lld, Both %lld)\n", same ? "yes" : "no", c[0], c[4], c[5], c[6]);
        printf("record_grow = %u", (unsigned)record_grow(&record, 23));
        printf(", kind = %u\n", (unsigned)record.kind);
        both.a = 1;
        both.b = 2.5;
        both.pair[1] = 4.0f;
        printf("both_sum = %.1f\n", both_sum(&both));
        {
            Block block = { 3.0f, 4.0f };
            printf("block_length_squared = %.1f\n", block_length_squared(&block));
        }
    }
    fflush(stdout);
    greet(3);
    printf("done\n");
    return 0;
}
