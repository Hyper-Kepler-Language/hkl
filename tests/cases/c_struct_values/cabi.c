/* The C side of main.hkl: the same structs, and functions that check what hkl
   gives them and give values back. Written by a script. */

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

static int failures = 0;
#define CHECK(c, what) do { if (!(c)) { printf("FAIL C %s\n", what); failures++; } } while (0)

int c_failures(void) { return failures; }

typedef struct SI8 {
    int8_t f0;
} SI8;

typedef struct SU8x3 {
    uint8_t f0;
    uint8_t f1;
    uint8_t f2;
} SU8x3;

typedef struct SI16x3 {
    int16_t f0;
    int16_t f1;
    int16_t f2;
} SI16x3;

typedef struct SI32x2 {
    int32_t f0;
    int32_t f1;
} SI32x2;

typedef struct SU32x5 {
    uint32_t f0;
    uint32_t f1;
    uint32_t f2;
    uint32_t f3;
    uint32_t f4;
} SU32x5;

typedef struct SI64x2 {
    int64_t f0;
    int64_t f1;
} SI64x2;

typedef struct SI8I64 {
    int8_t f0;
    int64_t f1;
} SI8I64;

typedef struct SU16x5 {
    uint16_t f0;
    uint16_t f1;
    uint16_t f2;
    uint16_t f3;
    uint16_t f4;
} SU16x5;

typedef struct SU8x17 {
    uint8_t f0;
    uint8_t f1;
    uint8_t f2;
    uint8_t f3;
    uint8_t f4;
    uint8_t f5;
    uint8_t f6;
    uint8_t f7;
    uint8_t f8;
    uint8_t f9;
    uint8_t f10;
    uint8_t f11;
    uint8_t f12;
    uint8_t f13;
    uint8_t f14;
    uint8_t f15;
    uint8_t f16;
} SU8x17;

typedef struct SU64x8 {
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    uint64_t f3;
    uint64_t f4;
    uint64_t f5;
    uint64_t f6;
    uint64_t f7;
} SU64x8;

typedef struct SF32 {
    float f0;
} SF32;

typedef struct SF32x2 {
    float f0;
    float f1;
} SF32x2;

typedef struct SF32x3 {
    float f0;
    float f1;
    float f2;
} SF32x3;

typedef struct SF32x4 {
    float f0;
    float f1;
    float f2;
    float f3;
} SF32x4;

typedef struct SF32x5 {
    float f0;
    float f1;
    float f2;
    float f3;
    float f4;
} SF32x5;

typedef struct SF64x2 {
    double f0;
    double f1;
} SF64x2;

typedef struct SF64x4 {
    double f0;
    double f1;
    double f2;
    double f3;
} SF64x4;

typedef struct SF32F64 {
    float f0;
    double f1;
} SF32F64;

typedef struct SV2V2 {
    SF32x2 f0;
    SF32x2 f1;
} SV2V2;

typedef struct SI32F32 {
    int32_t f0;
    float f1;
} SI32F32;

typedef struct SF64I32 {
    double f0;
    int32_t f1;
} SF64I32;

typedef struct SPI32 {
    void* f0;
    int32_t f1;
} SPI32;

typedef struct SBP {
    bool f0;
    void* f1;
} SBP;

typedef struct SB3 {
    bool f0;
    bool f1;
    bool f2;
} SB3;

typedef struct SEI32 {
    int32_t f0;
    int32_t f1;
} SEI32;

typedef struct SVector3 {
    float f0;
    float f1;
    float f2;
} SVector3;

typedef struct SColor {
    uint8_t f0;
    uint8_t f1;
    uint8_t f2;
    uint8_t f3;
} SColor;

typedef struct SMatrix {
    float f0;
    float f1;
    float f2;
    float f3;
    float f4;
    float f5;
    float f6;
    float f7;
    float f8;
    float f9;
    float f10;
    float f11;
    float f12;
    float f13;
    float f14;
    float f15;
} SMatrix;

typedef struct STexture {
    uint32_t f0;
    int32_t f1;
    int32_t f2;
    int32_t f3;
    int32_t f4;
} STexture;

typedef struct SCamera3D {
    SVector3 f0;
    SVector3 f1;
    SVector3 f2;
    float f3;
    int32_t f4;
} SCamera3D;

#pragma pack(push, 1)
typedef struct SP1I8I32 {
    int8_t f0;
    int32_t f1;
} SP1I8I32;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct SP1I8F32x2 {
    int8_t f0;
    float f1;
    float f2;
} SP1I8F32x2;
#pragma pack(pop)

#pragma pack(push, 2)
typedef struct __attribute__((aligned(8))) SP2I8I32I16 {
    int8_t f0;
    int32_t f1;
    int16_t f2;
} SP2I8I32I16;
#pragma pack(pop)

typedef struct __attribute__((aligned(16))) SA16F32x2 {
    float f0;
    float f1;
} SA16F32x2;

typedef struct __attribute__((aligned(16))) SA16F32x4 {
    float f0;
    float f1;
    float f2;
    float f3;
} SA16F32x4;

typedef struct SHoldsA16 {
    int8_t f0;
    SA16F32x2 f1;
} SHoldsA16;

static SI8 make_I8_1(void) {
    SI8 v;
    v.f0 = (int8_t)(6);
    return v;
}

static SI8 make_I8_2(void) {
    SI8 v;
    v.f0 = (int8_t)(9);
    return v;
}

static SI8 make_I8_3(void) {
    SI8 v;
    v.f0 = (int8_t)(-12);
    return v;
}

static SI8 make_I8_4(void) {
    SI8 v;
    v.f0 = (int8_t)(15);
    return v;
}

static SI8 make_I8_5(void) {
    SI8 v;
    v.f0 = (int8_t)(18);
    return v;
}

static SI8 make_I8_6(void) {
    SI8 v;
    v.f0 = (int8_t)(-21);
    return v;
}

static SI8 make_I8_7(void) {
    SI8 v;
    v.f0 = (int8_t)(24);
    return v;
}

static SI8 make_I8_8(void) {
    SI8 v;
    v.f0 = (int8_t)(27);
    return v;
}

static SI8 make_I8_9(void) {
    SI8 v;
    v.f0 = (int8_t)(-30);
    return v;
}

static SI8 make_I8_10(void) {
    SI8 v;
    v.f0 = (int8_t)(33);
    return v;
}

static SI8 make_I8_11(void) {
    SI8 v;
    v.f0 = (int8_t)(36);
    return v;
}

static bool same_I8(SI8 a, SI8 b) { return a.f0 == b.f0; }

SI8 hkl_named_I8(SI8 a, int32_t k);

SI8 c_echo_I8(SI8 a, int32_t k) {
    CHECK(same_I8(a, make_I8_1()) && k == 2, "echo I8 argument");
    return make_I8_2();
}

SI8 c_many1_I8(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SI8 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SI8 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 I8 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 I8 fractions");
    CHECK(same_I8(x, make_I8_3()), "many1 I8 x");
    CHECK(same_I8(y, make_I8_4()), "many1 I8 y");
    return make_I8_5();
}

SI8 c_many2_I8(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SI8 x, SI8 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 I8 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 I8 fractions");
    CHECK(same_I8(x, make_I8_6()), "many2 I8 x");
    CHECK(same_I8(y, make_I8_7()), "many2 I8 y");
    return make_I8_8();
}

int32_t c_call_I8(SI8 (*f)(SI8, int32_t)) {
    SI8 r = f(make_I8_9(), 3);
    CHECK(same_I8(r, make_I8_10()), "call I8 result");
    return 1;
}

int32_t c_call_many_I8(SI8 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SI8, double, double, double, double, double, double, double, SI8, int32_t)) {
    SI8 r = f(31, 32, 33, 34, 35, make_I8_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_I8_4(), 36);
    CHECK(same_I8(r, make_I8_11()), "call many I8 result");
    return 1;
}

SI8 (*c_get_echo_I8(void))(SI8, int32_t) { return c_echo_I8; }

int32_t c_named_I8(void) {
    SI8 r = hkl_named_I8(make_I8_9(), 3);
    CHECK(same_I8(r, make_I8_10()), "named I8 result");
    return 1;
}

static SU8x3 make_U8x3_1(void) {
    SU8x3 v;
    v.f0 = (uint8_t)166ULL;
    v.f1 = (uint8_t)103ULL;
    v.f2 = (uint8_t)40ULL;
    return v;
}

static SU8x3 make_U8x3_2(void) {
    SU8x3 v;
    v.f0 = (uint8_t)57ULL;
    v.f1 = (uint8_t)250ULL;
    v.f2 = (uint8_t)187ULL;
    return v;
}

static SU8x3 make_U8x3_3(void) {
    SU8x3 v;
    v.f0 = (uint8_t)204ULL;
    v.f1 = (uint8_t)141ULL;
    v.f2 = (uint8_t)78ULL;
    return v;
}

static SU8x3 make_U8x3_4(void) {
    SU8x3 v;
    v.f0 = (uint8_t)95ULL;
    v.f1 = (uint8_t)32ULL;
    v.f2 = (uint8_t)225ULL;
    return v;
}

static SU8x3 make_U8x3_5(void) {
    SU8x3 v;
    v.f0 = (uint8_t)242ULL;
    v.f1 = (uint8_t)179ULL;
    v.f2 = (uint8_t)116ULL;
    return v;
}

static SU8x3 make_U8x3_6(void) {
    SU8x3 v;
    v.f0 = (uint8_t)133ULL;
    v.f1 = (uint8_t)70ULL;
    v.f2 = (uint8_t)7ULL;
    return v;
}

static SU8x3 make_U8x3_7(void) {
    SU8x3 v;
    v.f0 = (uint8_t)24ULL;
    v.f1 = (uint8_t)217ULL;
    v.f2 = (uint8_t)154ULL;
    return v;
}

static SU8x3 make_U8x3_8(void) {
    SU8x3 v;
    v.f0 = (uint8_t)171ULL;
    v.f1 = (uint8_t)108ULL;
    v.f2 = (uint8_t)45ULL;
    return v;
}

static SU8x3 make_U8x3_9(void) {
    SU8x3 v;
    v.f0 = (uint8_t)62ULL;
    v.f1 = (uint8_t)255ULL;
    v.f2 = (uint8_t)192ULL;
    return v;
}

static SU8x3 make_U8x3_10(void) {
    SU8x3 v;
    v.f0 = (uint8_t)209ULL;
    v.f1 = (uint8_t)146ULL;
    v.f2 = (uint8_t)83ULL;
    return v;
}

static SU8x3 make_U8x3_11(void) {
    SU8x3 v;
    v.f0 = (uint8_t)100ULL;
    v.f1 = (uint8_t)37ULL;
    v.f2 = (uint8_t)230ULL;
    return v;
}

static bool same_U8x3(SU8x3 a, SU8x3 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2; }

SU8x3 hkl_named_U8x3(SU8x3 a, int32_t k);

SU8x3 c_echo_U8x3(SU8x3 a, int32_t k) {
    CHECK(same_U8x3(a, make_U8x3_1()) && k == 2, "echo U8x3 argument");
    return make_U8x3_2();
}

SU8x3 c_many1_U8x3(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SU8x3 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SU8x3 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 U8x3 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 U8x3 fractions");
    CHECK(same_U8x3(x, make_U8x3_3()), "many1 U8x3 x");
    CHECK(same_U8x3(y, make_U8x3_4()), "many1 U8x3 y");
    return make_U8x3_5();
}

SU8x3 c_many2_U8x3(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SU8x3 x, SU8x3 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 U8x3 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 U8x3 fractions");
    CHECK(same_U8x3(x, make_U8x3_6()), "many2 U8x3 x");
    CHECK(same_U8x3(y, make_U8x3_7()), "many2 U8x3 y");
    return make_U8x3_8();
}

int32_t c_call_U8x3(SU8x3 (*f)(SU8x3, int32_t)) {
    SU8x3 r = f(make_U8x3_9(), 3);
    CHECK(same_U8x3(r, make_U8x3_10()), "call U8x3 result");
    return 1;
}

int32_t c_call_many_U8x3(SU8x3 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SU8x3, double, double, double, double, double, double, double, SU8x3, int32_t)) {
    SU8x3 r = f(31, 32, 33, 34, 35, make_U8x3_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_U8x3_4(), 36);
    CHECK(same_U8x3(r, make_U8x3_11()), "call many U8x3 result");
    return 1;
}

SU8x3 (*c_get_echo_U8x3(void))(SU8x3, int32_t) { return c_echo_U8x3; }

int32_t c_named_U8x3(void) {
    SU8x3 r = hkl_named_U8x3(make_U8x3_9(), 3);
    CHECK(same_U8x3(r, make_U8x3_10()), "named U8x3 result");
    return 1;
}

static SI16x3 make_I16x3_1(void) {
    SI16x3 v;
    v.f0 = (int16_t)(134);
    v.f1 = (int16_t)(151);
    v.f2 = (int16_t)(-168);
    return v;
}

static SI16x3 make_I16x3_2(void) {
    SI16x3 v;
    v.f0 = (int16_t)(265);
    v.f1 = (int16_t)(-282);
    v.f2 = (int16_t)(299);
    return v;
}

static SI16x3 make_I16x3_3(void) {
    SI16x3 v;
    v.f0 = (int16_t)(-396);
    v.f1 = (int16_t)(413);
    v.f2 = (int16_t)(430);
    return v;
}

static SI16x3 make_I16x3_4(void) {
    SI16x3 v;
    v.f0 = (int16_t)(527);
    v.f1 = (int16_t)(544);
    v.f2 = (int16_t)(-561);
    return v;
}

static SI16x3 make_I16x3_5(void) {
    SI16x3 v;
    v.f0 = (int16_t)(658);
    v.f1 = (int16_t)(-675);
    v.f2 = (int16_t)(692);
    return v;
}

static SI16x3 make_I16x3_6(void) {
    SI16x3 v;
    v.f0 = (int16_t)(-789);
    v.f1 = (int16_t)(806);
    v.f2 = (int16_t)(823);
    return v;
}

static SI16x3 make_I16x3_7(void) {
    SI16x3 v;
    v.f0 = (int16_t)(920);
    v.f1 = (int16_t)(937);
    v.f2 = (int16_t)(-954);
    return v;
}

static SI16x3 make_I16x3_8(void) {
    SI16x3 v;
    v.f0 = (int16_t)(1051);
    v.f1 = (int16_t)(-1068);
    v.f2 = (int16_t)(1085);
    return v;
}

static SI16x3 make_I16x3_9(void) {
    SI16x3 v;
    v.f0 = (int16_t)(-1182);
    v.f1 = (int16_t)(1199);
    v.f2 = (int16_t)(1216);
    return v;
}

static SI16x3 make_I16x3_10(void) {
    SI16x3 v;
    v.f0 = (int16_t)(1313);
    v.f1 = (int16_t)(1330);
    v.f2 = (int16_t)(-1347);
    return v;
}

static SI16x3 make_I16x3_11(void) {
    SI16x3 v;
    v.f0 = (int16_t)(1444);
    v.f1 = (int16_t)(-1461);
    v.f2 = (int16_t)(1478);
    return v;
}

static bool same_I16x3(SI16x3 a, SI16x3 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2; }

SI16x3 hkl_named_I16x3(SI16x3 a, int32_t k);

SI16x3 c_echo_I16x3(SI16x3 a, int32_t k) {
    CHECK(same_I16x3(a, make_I16x3_1()) && k == 2, "echo I16x3 argument");
    return make_I16x3_2();
}

SI16x3 c_many1_I16x3(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SI16x3 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SI16x3 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 I16x3 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 I16x3 fractions");
    CHECK(same_I16x3(x, make_I16x3_3()), "many1 I16x3 x");
    CHECK(same_I16x3(y, make_I16x3_4()), "many1 I16x3 y");
    return make_I16x3_5();
}

SI16x3 c_many2_I16x3(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SI16x3 x, SI16x3 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 I16x3 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 I16x3 fractions");
    CHECK(same_I16x3(x, make_I16x3_6()), "many2 I16x3 x");
    CHECK(same_I16x3(y, make_I16x3_7()), "many2 I16x3 y");
    return make_I16x3_8();
}

int32_t c_call_I16x3(SI16x3 (*f)(SI16x3, int32_t)) {
    SI16x3 r = f(make_I16x3_9(), 3);
    CHECK(same_I16x3(r, make_I16x3_10()), "call I16x3 result");
    return 1;
}

int32_t c_call_many_I16x3(SI16x3 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SI16x3, double, double, double, double, double, double, double, SI16x3, int32_t)) {
    SI16x3 r = f(31, 32, 33, 34, 35, make_I16x3_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_I16x3_4(), 36);
    CHECK(same_I16x3(r, make_I16x3_11()), "call many I16x3 result");
    return 1;
}

SI16x3 (*c_get_echo_I16x3(void))(SI16x3, int32_t) { return c_echo_I16x3; }

int32_t c_named_I16x3(void) {
    SI16x3 r = hkl_named_I16x3(make_I16x3_9(), 3);
    CHECK(same_I16x3(r, make_I16x3_10()), "named I16x3 result");
    return 1;
}

static SI32x2 make_I32x2_1(void) {
    SI32x2 v;
    v.f0 = (int32_t)(134);
    v.f1 = (int32_t)(151);
    return v;
}

static SI32x2 make_I32x2_2(void) {
    SI32x2 v;
    v.f0 = (int32_t)(265);
    v.f1 = (int32_t)(-282);
    return v;
}

static SI32x2 make_I32x2_3(void) {
    SI32x2 v;
    v.f0 = (int32_t)(-396);
    v.f1 = (int32_t)(413);
    return v;
}

static SI32x2 make_I32x2_4(void) {
    SI32x2 v;
    v.f0 = (int32_t)(527);
    v.f1 = (int32_t)(544);
    return v;
}

static SI32x2 make_I32x2_5(void) {
    SI32x2 v;
    v.f0 = (int32_t)(658);
    v.f1 = (int32_t)(-675);
    return v;
}

static SI32x2 make_I32x2_6(void) {
    SI32x2 v;
    v.f0 = (int32_t)(-789);
    v.f1 = (int32_t)(806);
    return v;
}

static SI32x2 make_I32x2_7(void) {
    SI32x2 v;
    v.f0 = (int32_t)(920);
    v.f1 = (int32_t)(937);
    return v;
}

static SI32x2 make_I32x2_8(void) {
    SI32x2 v;
    v.f0 = (int32_t)(1051);
    v.f1 = (int32_t)(-1068);
    return v;
}

static SI32x2 make_I32x2_9(void) {
    SI32x2 v;
    v.f0 = (int32_t)(-1182);
    v.f1 = (int32_t)(1199);
    return v;
}

static SI32x2 make_I32x2_10(void) {
    SI32x2 v;
    v.f0 = (int32_t)(1313);
    v.f1 = (int32_t)(1330);
    return v;
}

static SI32x2 make_I32x2_11(void) {
    SI32x2 v;
    v.f0 = (int32_t)(1444);
    v.f1 = (int32_t)(-1461);
    return v;
}

static bool same_I32x2(SI32x2 a, SI32x2 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SI32x2 hkl_named_I32x2(SI32x2 a, int32_t k);

SI32x2 c_echo_I32x2(SI32x2 a, int32_t k) {
    CHECK(same_I32x2(a, make_I32x2_1()) && k == 2, "echo I32x2 argument");
    return make_I32x2_2();
}

SI32x2 c_many1_I32x2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SI32x2 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SI32x2 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 I32x2 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 I32x2 fractions");
    CHECK(same_I32x2(x, make_I32x2_3()), "many1 I32x2 x");
    CHECK(same_I32x2(y, make_I32x2_4()), "many1 I32x2 y");
    return make_I32x2_5();
}

SI32x2 c_many2_I32x2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SI32x2 x, SI32x2 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 I32x2 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 I32x2 fractions");
    CHECK(same_I32x2(x, make_I32x2_6()), "many2 I32x2 x");
    CHECK(same_I32x2(y, make_I32x2_7()), "many2 I32x2 y");
    return make_I32x2_8();
}

int32_t c_call_I32x2(SI32x2 (*f)(SI32x2, int32_t)) {
    SI32x2 r = f(make_I32x2_9(), 3);
    CHECK(same_I32x2(r, make_I32x2_10()), "call I32x2 result");
    return 1;
}

int32_t c_call_many_I32x2(SI32x2 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SI32x2, double, double, double, double, double, double, double, SI32x2, int32_t)) {
    SI32x2 r = f(31, 32, 33, 34, 35, make_I32x2_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_I32x2_4(), 36);
    CHECK(same_I32x2(r, make_I32x2_11()), "call many I32x2 result");
    return 1;
}

SI32x2 (*c_get_echo_I32x2(void))(SI32x2, int32_t) { return c_echo_I32x2; }

int32_t c_named_I32x2(void) {
    SI32x2 r = hkl_named_I32x2(make_I32x2_9(), 3);
    CHECK(same_I32x2(r, make_I32x2_10()), "named I32x2 result");
    return 1;
}

static SU32x5 make_U32x5_1(void) {
    SU32x5 v;
    v.f0 = (uint32_t)3507073702ULL;
    v.f1 = (uint32_t)1387841383ULL;
    v.f2 = (uint32_t)3563576360ULL;
    v.f3 = (uint32_t)1444344041ULL;
    v.f4 = (uint32_t)3620079018ULL;
    return v;
}

static SU32x5 make_U32x5_2(void) {
    SU32x5 v;
    v.f0 = (uint32_t)3345807417ULL;
    v.f1 = (uint32_t)1226575098ULL;
    v.f2 = (uint32_t)3402310075ULL;
    v.f3 = (uint32_t)1283077756ULL;
    v.f4 = (uint32_t)3458812733ULL;
    return v;
}

static SU32x5 make_U32x5_3(void) {
    SU32x5 v;
    v.f0 = (uint32_t)3184541132ULL;
    v.f1 = (uint32_t)1065308813ULL;
    v.f2 = (uint32_t)3241043790ULL;
    v.f3 = (uint32_t)1121811471ULL;
    v.f4 = (uint32_t)3297546448ULL;
    return v;
}

static SU32x5 make_U32x5_4(void) {
    SU32x5 v;
    v.f0 = (uint32_t)3023274847ULL;
    v.f1 = (uint32_t)904042528ULL;
    v.f2 = (uint32_t)3079777505ULL;
    v.f3 = (uint32_t)960545186ULL;
    v.f4 = (uint32_t)3136280163ULL;
    return v;
}

static SU32x5 make_U32x5_5(void) {
    SU32x5 v;
    v.f0 = (uint32_t)2862008562ULL;
    v.f1 = (uint32_t)742776243ULL;
    v.f2 = (uint32_t)2918511220ULL;
    v.f3 = (uint32_t)799278901ULL;
    v.f4 = (uint32_t)2975013878ULL;
    return v;
}

static SU32x5 make_U32x5_6(void) {
    SU32x5 v;
    v.f0 = (uint32_t)2700742277ULL;
    v.f1 = (uint32_t)581509958ULL;
    v.f2 = (uint32_t)2757244935ULL;
    v.f3 = (uint32_t)638012616ULL;
    v.f4 = (uint32_t)2813747593ULL;
    return v;
}

static SU32x5 make_U32x5_7(void) {
    SU32x5 v;
    v.f0 = (uint32_t)2539475992ULL;
    v.f1 = (uint32_t)420243673ULL;
    v.f2 = (uint32_t)2595978650ULL;
    v.f3 = (uint32_t)476746331ULL;
    v.f4 = (uint32_t)2652481308ULL;
    return v;
}

static SU32x5 make_U32x5_8(void) {
    SU32x5 v;
    v.f0 = (uint32_t)2378209707ULL;
    v.f1 = (uint32_t)258977388ULL;
    v.f2 = (uint32_t)2434712365ULL;
    v.f3 = (uint32_t)315480046ULL;
    v.f4 = (uint32_t)2491215023ULL;
    return v;
}

static SU32x5 make_U32x5_9(void) {
    SU32x5 v;
    v.f0 = (uint32_t)2216943422ULL;
    v.f1 = (uint32_t)97711103ULL;
    v.f2 = (uint32_t)2273446080ULL;
    v.f3 = (uint32_t)154213761ULL;
    v.f4 = (uint32_t)2329948738ULL;
    return v;
}

static SU32x5 make_U32x5_10(void) {
    SU32x5 v;
    v.f0 = (uint32_t)2055677137ULL;
    v.f1 = (uint32_t)4231412114ULL;
    v.f2 = (uint32_t)2112179795ULL;
    v.f3 = (uint32_t)4287914772ULL;
    v.f4 = (uint32_t)2168682453ULL;
    return v;
}

static SU32x5 make_U32x5_11(void) {
    SU32x5 v;
    v.f0 = (uint32_t)1894410852ULL;
    v.f1 = (uint32_t)4070145829ULL;
    v.f2 = (uint32_t)1950913510ULL;
    v.f3 = (uint32_t)4126648487ULL;
    v.f4 = (uint32_t)2007416168ULL;
    return v;
}

static bool same_U32x5(SU32x5 a, SU32x5 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3 && a.f4 == b.f4; }

SU32x5 hkl_named_U32x5(SU32x5 a, int32_t k);

SU32x5 c_echo_U32x5(SU32x5 a, int32_t k) {
    CHECK(same_U32x5(a, make_U32x5_1()) && k == 2, "echo U32x5 argument");
    return make_U32x5_2();
}

SU32x5 c_many1_U32x5(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SU32x5 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SU32x5 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 U32x5 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 U32x5 fractions");
    CHECK(same_U32x5(x, make_U32x5_3()), "many1 U32x5 x");
    CHECK(same_U32x5(y, make_U32x5_4()), "many1 U32x5 y");
    return make_U32x5_5();
}

SU32x5 c_many2_U32x5(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SU32x5 x, SU32x5 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 U32x5 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 U32x5 fractions");
    CHECK(same_U32x5(x, make_U32x5_6()), "many2 U32x5 x");
    CHECK(same_U32x5(y, make_U32x5_7()), "many2 U32x5 y");
    return make_U32x5_8();
}

int32_t c_call_U32x5(SU32x5 (*f)(SU32x5, int32_t)) {
    SU32x5 r = f(make_U32x5_9(), 3);
    CHECK(same_U32x5(r, make_U32x5_10()), "call U32x5 result");
    return 1;
}

int32_t c_call_many_U32x5(SU32x5 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SU32x5, double, double, double, double, double, double, double, SU32x5, int32_t)) {
    SU32x5 r = f(31, 32, 33, 34, 35, make_U32x5_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_U32x5_4(), 36);
    CHECK(same_U32x5(r, make_U32x5_11()), "call many U32x5 result");
    return 1;
}

SU32x5 (*c_get_echo_U32x5(void))(SU32x5, int32_t) { return c_echo_U32x5; }

int32_t c_named_U32x5(void) {
    SU32x5 r = hkl_named_U32x5(make_U32x5_9(), 3);
    CHECK(same_U32x5(r, make_U32x5_10()), "named U32x5 result");
    return 1;
}

static SI64x2 make_I64x2_1(void) {
    SI64x2 v;
    v.f0 = (int64_t)(134);
    v.f1 = (int64_t)(151);
    return v;
}

static SI64x2 make_I64x2_2(void) {
    SI64x2 v;
    v.f0 = (int64_t)(265);
    v.f1 = (int64_t)(-282LL);
    return v;
}

static SI64x2 make_I64x2_3(void) {
    SI64x2 v;
    v.f0 = (int64_t)(-396LL);
    v.f1 = (int64_t)(413);
    return v;
}

static SI64x2 make_I64x2_4(void) {
    SI64x2 v;
    v.f0 = (int64_t)(527);
    v.f1 = (int64_t)(544);
    return v;
}

static SI64x2 make_I64x2_5(void) {
    SI64x2 v;
    v.f0 = (int64_t)(658);
    v.f1 = (int64_t)(-675LL);
    return v;
}

static SI64x2 make_I64x2_6(void) {
    SI64x2 v;
    v.f0 = (int64_t)(-789LL);
    v.f1 = (int64_t)(806);
    return v;
}

static SI64x2 make_I64x2_7(void) {
    SI64x2 v;
    v.f0 = (int64_t)(920);
    v.f1 = (int64_t)(937);
    return v;
}

static SI64x2 make_I64x2_8(void) {
    SI64x2 v;
    v.f0 = (int64_t)(1051);
    v.f1 = (int64_t)(-1068LL);
    return v;
}

static SI64x2 make_I64x2_9(void) {
    SI64x2 v;
    v.f0 = (int64_t)(-1182LL);
    v.f1 = (int64_t)(1199);
    return v;
}

static SI64x2 make_I64x2_10(void) {
    SI64x2 v;
    v.f0 = (int64_t)(1313);
    v.f1 = (int64_t)(1330);
    return v;
}

static SI64x2 make_I64x2_11(void) {
    SI64x2 v;
    v.f0 = (int64_t)(1444);
    v.f1 = (int64_t)(-1461LL);
    return v;
}

static bool same_I64x2(SI64x2 a, SI64x2 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SI64x2 hkl_named_I64x2(SI64x2 a, int32_t k);

SI64x2 c_echo_I64x2(SI64x2 a, int32_t k) {
    CHECK(same_I64x2(a, make_I64x2_1()) && k == 2, "echo I64x2 argument");
    return make_I64x2_2();
}

SI64x2 c_many1_I64x2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SI64x2 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SI64x2 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 I64x2 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 I64x2 fractions");
    CHECK(same_I64x2(x, make_I64x2_3()), "many1 I64x2 x");
    CHECK(same_I64x2(y, make_I64x2_4()), "many1 I64x2 y");
    return make_I64x2_5();
}

SI64x2 c_many2_I64x2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SI64x2 x, SI64x2 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 I64x2 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 I64x2 fractions");
    CHECK(same_I64x2(x, make_I64x2_6()), "many2 I64x2 x");
    CHECK(same_I64x2(y, make_I64x2_7()), "many2 I64x2 y");
    return make_I64x2_8();
}

int32_t c_call_I64x2(SI64x2 (*f)(SI64x2, int32_t)) {
    SI64x2 r = f(make_I64x2_9(), 3);
    CHECK(same_I64x2(r, make_I64x2_10()), "call I64x2 result");
    return 1;
}

int32_t c_call_many_I64x2(SI64x2 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SI64x2, double, double, double, double, double, double, double, SI64x2, int32_t)) {
    SI64x2 r = f(31, 32, 33, 34, 35, make_I64x2_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_I64x2_4(), 36);
    CHECK(same_I64x2(r, make_I64x2_11()), "call many I64x2 result");
    return 1;
}

SI64x2 (*c_get_echo_I64x2(void))(SI64x2, int32_t) { return c_echo_I64x2; }

int32_t c_named_I64x2(void) {
    SI64x2 r = hkl_named_I64x2(make_I64x2_9(), 3);
    CHECK(same_I64x2(r, make_I64x2_10()), "named I64x2 result");
    return 1;
}

static SI8I64 make_I8I64_1(void) {
    SI8I64 v;
    v.f0 = (int8_t)(6);
    v.f1 = (int64_t)(151);
    return v;
}

static SI8I64 make_I8I64_2(void) {
    SI8I64 v;
    v.f0 = (int8_t)(9);
    v.f1 = (int64_t)(-282LL);
    return v;
}

static SI8I64 make_I8I64_3(void) {
    SI8I64 v;
    v.f0 = (int8_t)(-12);
    v.f1 = (int64_t)(413);
    return v;
}

static SI8I64 make_I8I64_4(void) {
    SI8I64 v;
    v.f0 = (int8_t)(15);
    v.f1 = (int64_t)(544);
    return v;
}

static SI8I64 make_I8I64_5(void) {
    SI8I64 v;
    v.f0 = (int8_t)(18);
    v.f1 = (int64_t)(-675LL);
    return v;
}

static SI8I64 make_I8I64_6(void) {
    SI8I64 v;
    v.f0 = (int8_t)(-21);
    v.f1 = (int64_t)(806);
    return v;
}

static SI8I64 make_I8I64_7(void) {
    SI8I64 v;
    v.f0 = (int8_t)(24);
    v.f1 = (int64_t)(937);
    return v;
}

static SI8I64 make_I8I64_8(void) {
    SI8I64 v;
    v.f0 = (int8_t)(27);
    v.f1 = (int64_t)(-1068LL);
    return v;
}

static SI8I64 make_I8I64_9(void) {
    SI8I64 v;
    v.f0 = (int8_t)(-30);
    v.f1 = (int64_t)(1199);
    return v;
}

static SI8I64 make_I8I64_10(void) {
    SI8I64 v;
    v.f0 = (int8_t)(33);
    v.f1 = (int64_t)(1330);
    return v;
}

static SI8I64 make_I8I64_11(void) {
    SI8I64 v;
    v.f0 = (int8_t)(36);
    v.f1 = (int64_t)(-1461LL);
    return v;
}

static bool same_I8I64(SI8I64 a, SI8I64 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SI8I64 hkl_named_I8I64(SI8I64 a, int32_t k);

SI8I64 c_echo_I8I64(SI8I64 a, int32_t k) {
    CHECK(same_I8I64(a, make_I8I64_1()) && k == 2, "echo I8I64 argument");
    return make_I8I64_2();
}

SI8I64 c_many1_I8I64(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SI8I64 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SI8I64 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 I8I64 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 I8I64 fractions");
    CHECK(same_I8I64(x, make_I8I64_3()), "many1 I8I64 x");
    CHECK(same_I8I64(y, make_I8I64_4()), "many1 I8I64 y");
    return make_I8I64_5();
}

SI8I64 c_many2_I8I64(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SI8I64 x, SI8I64 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 I8I64 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 I8I64 fractions");
    CHECK(same_I8I64(x, make_I8I64_6()), "many2 I8I64 x");
    CHECK(same_I8I64(y, make_I8I64_7()), "many2 I8I64 y");
    return make_I8I64_8();
}

int32_t c_call_I8I64(SI8I64 (*f)(SI8I64, int32_t)) {
    SI8I64 r = f(make_I8I64_9(), 3);
    CHECK(same_I8I64(r, make_I8I64_10()), "call I8I64 result");
    return 1;
}

int32_t c_call_many_I8I64(SI8I64 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SI8I64, double, double, double, double, double, double, double, SI8I64, int32_t)) {
    SI8I64 r = f(31, 32, 33, 34, 35, make_I8I64_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_I8I64_4(), 36);
    CHECK(same_I8I64(r, make_I8I64_11()), "call many I8I64 result");
    return 1;
}

SI8I64 (*c_get_echo_I8I64(void))(SI8I64, int32_t) { return c_echo_I8I64; }

int32_t c_named_I8I64(void) {
    SI8I64 r = hkl_named_I8I64(make_I8I64_9(), 3);
    CHECK(same_I8I64(r, make_I8I64_10()), "named I8I64 result");
    return 1;
}

static SU16x5 make_U16x5_1(void) {
    SU16x5 v;
    v.f0 = (uint16_t)45734ULL;
    v.f1 = (uint16_t)51047ULL;
    v.f2 = (uint16_t)56360ULL;
    v.f3 = (uint16_t)61673ULL;
    v.f4 = (uint16_t)1450ULL;
    return v;
}

static SU16x5 make_U16x5_2(void) {
    SU16x5 v;
    v.f0 = (uint16_t)63545ULL;
    v.f1 = (uint16_t)3322ULL;
    v.f2 = (uint16_t)8635ULL;
    v.f3 = (uint16_t)13948ULL;
    v.f4 = (uint16_t)19261ULL;
    return v;
}

static SU16x5 make_U16x5_3(void) {
    SU16x5 v;
    v.f0 = (uint16_t)15820ULL;
    v.f1 = (uint16_t)21133ULL;
    v.f2 = (uint16_t)26446ULL;
    v.f3 = (uint16_t)31759ULL;
    v.f4 = (uint16_t)37072ULL;
    return v;
}

static SU16x5 make_U16x5_4(void) {
    SU16x5 v;
    v.f0 = (uint16_t)33631ULL;
    v.f1 = (uint16_t)38944ULL;
    v.f2 = (uint16_t)44257ULL;
    v.f3 = (uint16_t)49570ULL;
    v.f4 = (uint16_t)54883ULL;
    return v;
}

static SU16x5 make_U16x5_5(void) {
    SU16x5 v;
    v.f0 = (uint16_t)51442ULL;
    v.f1 = (uint16_t)56755ULL;
    v.f2 = (uint16_t)62068ULL;
    v.f3 = (uint16_t)1845ULL;
    v.f4 = (uint16_t)7158ULL;
    return v;
}

static SU16x5 make_U16x5_6(void) {
    SU16x5 v;
    v.f0 = (uint16_t)3717ULL;
    v.f1 = (uint16_t)9030ULL;
    v.f2 = (uint16_t)14343ULL;
    v.f3 = (uint16_t)19656ULL;
    v.f4 = (uint16_t)24969ULL;
    return v;
}

static SU16x5 make_U16x5_7(void) {
    SU16x5 v;
    v.f0 = (uint16_t)21528ULL;
    v.f1 = (uint16_t)26841ULL;
    v.f2 = (uint16_t)32154ULL;
    v.f3 = (uint16_t)37467ULL;
    v.f4 = (uint16_t)42780ULL;
    return v;
}

static SU16x5 make_U16x5_8(void) {
    SU16x5 v;
    v.f0 = (uint16_t)39339ULL;
    v.f1 = (uint16_t)44652ULL;
    v.f2 = (uint16_t)49965ULL;
    v.f3 = (uint16_t)55278ULL;
    v.f4 = (uint16_t)60591ULL;
    return v;
}

static SU16x5 make_U16x5_9(void) {
    SU16x5 v;
    v.f0 = (uint16_t)57150ULL;
    v.f1 = (uint16_t)62463ULL;
    v.f2 = (uint16_t)2240ULL;
    v.f3 = (uint16_t)7553ULL;
    v.f4 = (uint16_t)12866ULL;
    return v;
}

static SU16x5 make_U16x5_10(void) {
    SU16x5 v;
    v.f0 = (uint16_t)9425ULL;
    v.f1 = (uint16_t)14738ULL;
    v.f2 = (uint16_t)20051ULL;
    v.f3 = (uint16_t)25364ULL;
    v.f4 = (uint16_t)30677ULL;
    return v;
}

static SU16x5 make_U16x5_11(void) {
    SU16x5 v;
    v.f0 = (uint16_t)27236ULL;
    v.f1 = (uint16_t)32549ULL;
    v.f2 = (uint16_t)37862ULL;
    v.f3 = (uint16_t)43175ULL;
    v.f4 = (uint16_t)48488ULL;
    return v;
}

static bool same_U16x5(SU16x5 a, SU16x5 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3 && a.f4 == b.f4; }

SU16x5 hkl_named_U16x5(SU16x5 a, int32_t k);

SU16x5 c_echo_U16x5(SU16x5 a, int32_t k) {
    CHECK(same_U16x5(a, make_U16x5_1()) && k == 2, "echo U16x5 argument");
    return make_U16x5_2();
}

SU16x5 c_many1_U16x5(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SU16x5 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SU16x5 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 U16x5 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 U16x5 fractions");
    CHECK(same_U16x5(x, make_U16x5_3()), "many1 U16x5 x");
    CHECK(same_U16x5(y, make_U16x5_4()), "many1 U16x5 y");
    return make_U16x5_5();
}

SU16x5 c_many2_U16x5(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SU16x5 x, SU16x5 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 U16x5 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 U16x5 fractions");
    CHECK(same_U16x5(x, make_U16x5_6()), "many2 U16x5 x");
    CHECK(same_U16x5(y, make_U16x5_7()), "many2 U16x5 y");
    return make_U16x5_8();
}

int32_t c_call_U16x5(SU16x5 (*f)(SU16x5, int32_t)) {
    SU16x5 r = f(make_U16x5_9(), 3);
    CHECK(same_U16x5(r, make_U16x5_10()), "call U16x5 result");
    return 1;
}

int32_t c_call_many_U16x5(SU16x5 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SU16x5, double, double, double, double, double, double, double, SU16x5, int32_t)) {
    SU16x5 r = f(31, 32, 33, 34, 35, make_U16x5_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_U16x5_4(), 36);
    CHECK(same_U16x5(r, make_U16x5_11()), "call many U16x5 result");
    return 1;
}

SU16x5 (*c_get_echo_U16x5(void))(SU16x5, int32_t) { return c_echo_U16x5; }

int32_t c_named_U16x5(void) {
    SU16x5 r = hkl_named_U16x5(make_U16x5_9(), 3);
    CHECK(same_U16x5(r, make_U16x5_10()), "named U16x5 result");
    return 1;
}

static SU8x17 make_U8x17_1(void) {
    SU8x17 v;
    v.f0 = (uint8_t)166ULL;
    v.f1 = (uint8_t)103ULL;
    v.f2 = (uint8_t)40ULL;
    v.f3 = (uint8_t)233ULL;
    v.f4 = (uint8_t)170ULL;
    v.f5 = (uint8_t)107ULL;
    v.f6 = (uint8_t)44ULL;
    v.f7 = (uint8_t)237ULL;
    v.f8 = (uint8_t)174ULL;
    v.f9 = (uint8_t)111ULL;
    v.f10 = (uint8_t)48ULL;
    v.f11 = (uint8_t)241ULL;
    v.f12 = (uint8_t)178ULL;
    v.f13 = (uint8_t)115ULL;
    v.f14 = (uint8_t)52ULL;
    v.f15 = (uint8_t)245ULL;
    v.f16 = (uint8_t)182ULL;
    return v;
}

static SU8x17 make_U8x17_2(void) {
    SU8x17 v;
    v.f0 = (uint8_t)57ULL;
    v.f1 = (uint8_t)250ULL;
    v.f2 = (uint8_t)187ULL;
    v.f3 = (uint8_t)124ULL;
    v.f4 = (uint8_t)61ULL;
    v.f5 = (uint8_t)254ULL;
    v.f6 = (uint8_t)191ULL;
    v.f7 = (uint8_t)128ULL;
    v.f8 = (uint8_t)65ULL;
    v.f9 = (uint8_t)2ULL;
    v.f10 = (uint8_t)195ULL;
    v.f11 = (uint8_t)132ULL;
    v.f12 = (uint8_t)69ULL;
    v.f13 = (uint8_t)6ULL;
    v.f14 = (uint8_t)199ULL;
    v.f15 = (uint8_t)136ULL;
    v.f16 = (uint8_t)73ULL;
    return v;
}

static SU8x17 make_U8x17_3(void) {
    SU8x17 v;
    v.f0 = (uint8_t)204ULL;
    v.f1 = (uint8_t)141ULL;
    v.f2 = (uint8_t)78ULL;
    v.f3 = (uint8_t)15ULL;
    v.f4 = (uint8_t)208ULL;
    v.f5 = (uint8_t)145ULL;
    v.f6 = (uint8_t)82ULL;
    v.f7 = (uint8_t)19ULL;
    v.f8 = (uint8_t)212ULL;
    v.f9 = (uint8_t)149ULL;
    v.f10 = (uint8_t)86ULL;
    v.f11 = (uint8_t)23ULL;
    v.f12 = (uint8_t)216ULL;
    v.f13 = (uint8_t)153ULL;
    v.f14 = (uint8_t)90ULL;
    v.f15 = (uint8_t)27ULL;
    v.f16 = (uint8_t)220ULL;
    return v;
}

static SU8x17 make_U8x17_4(void) {
    SU8x17 v;
    v.f0 = (uint8_t)95ULL;
    v.f1 = (uint8_t)32ULL;
    v.f2 = (uint8_t)225ULL;
    v.f3 = (uint8_t)162ULL;
    v.f4 = (uint8_t)99ULL;
    v.f5 = (uint8_t)36ULL;
    v.f6 = (uint8_t)229ULL;
    v.f7 = (uint8_t)166ULL;
    v.f8 = (uint8_t)103ULL;
    v.f9 = (uint8_t)40ULL;
    v.f10 = (uint8_t)233ULL;
    v.f11 = (uint8_t)170ULL;
    v.f12 = (uint8_t)107ULL;
    v.f13 = (uint8_t)44ULL;
    v.f14 = (uint8_t)237ULL;
    v.f15 = (uint8_t)174ULL;
    v.f16 = (uint8_t)111ULL;
    return v;
}

static SU8x17 make_U8x17_5(void) {
    SU8x17 v;
    v.f0 = (uint8_t)242ULL;
    v.f1 = (uint8_t)179ULL;
    v.f2 = (uint8_t)116ULL;
    v.f3 = (uint8_t)53ULL;
    v.f4 = (uint8_t)246ULL;
    v.f5 = (uint8_t)183ULL;
    v.f6 = (uint8_t)120ULL;
    v.f7 = (uint8_t)57ULL;
    v.f8 = (uint8_t)250ULL;
    v.f9 = (uint8_t)187ULL;
    v.f10 = (uint8_t)124ULL;
    v.f11 = (uint8_t)61ULL;
    v.f12 = (uint8_t)254ULL;
    v.f13 = (uint8_t)191ULL;
    v.f14 = (uint8_t)128ULL;
    v.f15 = (uint8_t)65ULL;
    v.f16 = (uint8_t)2ULL;
    return v;
}

static SU8x17 make_U8x17_6(void) {
    SU8x17 v;
    v.f0 = (uint8_t)133ULL;
    v.f1 = (uint8_t)70ULL;
    v.f2 = (uint8_t)7ULL;
    v.f3 = (uint8_t)200ULL;
    v.f4 = (uint8_t)137ULL;
    v.f5 = (uint8_t)74ULL;
    v.f6 = (uint8_t)11ULL;
    v.f7 = (uint8_t)204ULL;
    v.f8 = (uint8_t)141ULL;
    v.f9 = (uint8_t)78ULL;
    v.f10 = (uint8_t)15ULL;
    v.f11 = (uint8_t)208ULL;
    v.f12 = (uint8_t)145ULL;
    v.f13 = (uint8_t)82ULL;
    v.f14 = (uint8_t)19ULL;
    v.f15 = (uint8_t)212ULL;
    v.f16 = (uint8_t)149ULL;
    return v;
}

static SU8x17 make_U8x17_7(void) {
    SU8x17 v;
    v.f0 = (uint8_t)24ULL;
    v.f1 = (uint8_t)217ULL;
    v.f2 = (uint8_t)154ULL;
    v.f3 = (uint8_t)91ULL;
    v.f4 = (uint8_t)28ULL;
    v.f5 = (uint8_t)221ULL;
    v.f6 = (uint8_t)158ULL;
    v.f7 = (uint8_t)95ULL;
    v.f8 = (uint8_t)32ULL;
    v.f9 = (uint8_t)225ULL;
    v.f10 = (uint8_t)162ULL;
    v.f11 = (uint8_t)99ULL;
    v.f12 = (uint8_t)36ULL;
    v.f13 = (uint8_t)229ULL;
    v.f14 = (uint8_t)166ULL;
    v.f15 = (uint8_t)103ULL;
    v.f16 = (uint8_t)40ULL;
    return v;
}

static SU8x17 make_U8x17_8(void) {
    SU8x17 v;
    v.f0 = (uint8_t)171ULL;
    v.f1 = (uint8_t)108ULL;
    v.f2 = (uint8_t)45ULL;
    v.f3 = (uint8_t)238ULL;
    v.f4 = (uint8_t)175ULL;
    v.f5 = (uint8_t)112ULL;
    v.f6 = (uint8_t)49ULL;
    v.f7 = (uint8_t)242ULL;
    v.f8 = (uint8_t)179ULL;
    v.f9 = (uint8_t)116ULL;
    v.f10 = (uint8_t)53ULL;
    v.f11 = (uint8_t)246ULL;
    v.f12 = (uint8_t)183ULL;
    v.f13 = (uint8_t)120ULL;
    v.f14 = (uint8_t)57ULL;
    v.f15 = (uint8_t)250ULL;
    v.f16 = (uint8_t)187ULL;
    return v;
}

static SU8x17 make_U8x17_9(void) {
    SU8x17 v;
    v.f0 = (uint8_t)62ULL;
    v.f1 = (uint8_t)255ULL;
    v.f2 = (uint8_t)192ULL;
    v.f3 = (uint8_t)129ULL;
    v.f4 = (uint8_t)66ULL;
    v.f5 = (uint8_t)3ULL;
    v.f6 = (uint8_t)196ULL;
    v.f7 = (uint8_t)133ULL;
    v.f8 = (uint8_t)70ULL;
    v.f9 = (uint8_t)7ULL;
    v.f10 = (uint8_t)200ULL;
    v.f11 = (uint8_t)137ULL;
    v.f12 = (uint8_t)74ULL;
    v.f13 = (uint8_t)11ULL;
    v.f14 = (uint8_t)204ULL;
    v.f15 = (uint8_t)141ULL;
    v.f16 = (uint8_t)78ULL;
    return v;
}

static SU8x17 make_U8x17_10(void) {
    SU8x17 v;
    v.f0 = (uint8_t)209ULL;
    v.f1 = (uint8_t)146ULL;
    v.f2 = (uint8_t)83ULL;
    v.f3 = (uint8_t)20ULL;
    v.f4 = (uint8_t)213ULL;
    v.f5 = (uint8_t)150ULL;
    v.f6 = (uint8_t)87ULL;
    v.f7 = (uint8_t)24ULL;
    v.f8 = (uint8_t)217ULL;
    v.f9 = (uint8_t)154ULL;
    v.f10 = (uint8_t)91ULL;
    v.f11 = (uint8_t)28ULL;
    v.f12 = (uint8_t)221ULL;
    v.f13 = (uint8_t)158ULL;
    v.f14 = (uint8_t)95ULL;
    v.f15 = (uint8_t)32ULL;
    v.f16 = (uint8_t)225ULL;
    return v;
}

static SU8x17 make_U8x17_11(void) {
    SU8x17 v;
    v.f0 = (uint8_t)100ULL;
    v.f1 = (uint8_t)37ULL;
    v.f2 = (uint8_t)230ULL;
    v.f3 = (uint8_t)167ULL;
    v.f4 = (uint8_t)104ULL;
    v.f5 = (uint8_t)41ULL;
    v.f6 = (uint8_t)234ULL;
    v.f7 = (uint8_t)171ULL;
    v.f8 = (uint8_t)108ULL;
    v.f9 = (uint8_t)45ULL;
    v.f10 = (uint8_t)238ULL;
    v.f11 = (uint8_t)175ULL;
    v.f12 = (uint8_t)112ULL;
    v.f13 = (uint8_t)49ULL;
    v.f14 = (uint8_t)242ULL;
    v.f15 = (uint8_t)179ULL;
    v.f16 = (uint8_t)116ULL;
    return v;
}

static bool same_U8x17(SU8x17 a, SU8x17 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3 && a.f4 == b.f4 && a.f5 == b.f5 && a.f6 == b.f6 && a.f7 == b.f7 && a.f8 == b.f8 && a.f9 == b.f9 && a.f10 == b.f10 && a.f11 == b.f11 && a.f12 == b.f12 && a.f13 == b.f13 && a.f14 == b.f14 && a.f15 == b.f15 && a.f16 == b.f16; }

SU8x17 hkl_named_U8x17(SU8x17 a, int32_t k);

SU8x17 c_echo_U8x17(SU8x17 a, int32_t k) {
    CHECK(same_U8x17(a, make_U8x17_1()) && k == 2, "echo U8x17 argument");
    return make_U8x17_2();
}

SU8x17 c_many1_U8x17(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SU8x17 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SU8x17 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 U8x17 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 U8x17 fractions");
    CHECK(same_U8x17(x, make_U8x17_3()), "many1 U8x17 x");
    CHECK(same_U8x17(y, make_U8x17_4()), "many1 U8x17 y");
    return make_U8x17_5();
}

SU8x17 c_many2_U8x17(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SU8x17 x, SU8x17 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 U8x17 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 U8x17 fractions");
    CHECK(same_U8x17(x, make_U8x17_6()), "many2 U8x17 x");
    CHECK(same_U8x17(y, make_U8x17_7()), "many2 U8x17 y");
    return make_U8x17_8();
}

int32_t c_call_U8x17(SU8x17 (*f)(SU8x17, int32_t)) {
    SU8x17 r = f(make_U8x17_9(), 3);
    CHECK(same_U8x17(r, make_U8x17_10()), "call U8x17 result");
    return 1;
}

int32_t c_call_many_U8x17(SU8x17 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SU8x17, double, double, double, double, double, double, double, SU8x17, int32_t)) {
    SU8x17 r = f(31, 32, 33, 34, 35, make_U8x17_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_U8x17_4(), 36);
    CHECK(same_U8x17(r, make_U8x17_11()), "call many U8x17 result");
    return 1;
}

SU8x17 (*c_get_echo_U8x17(void))(SU8x17, int32_t) { return c_echo_U8x17; }

int32_t c_named_U8x17(void) {
    SU8x17 r = hkl_named_U8x17(make_U8x17_9(), 3);
    CHECK(same_U8x17(r, make_U8x17_10()), "named U8x17 result");
    return 1;
}

static SU64x8 make_U64x8_1(void) {
    SU64x8 v;
    v.f0 = (uint64_t)355694391974ULL;
    v.f1 = (uint64_t)400819799911ULL;
    v.f2 = (uint64_t)445945207848ULL;
    v.f3 = (uint64_t)491070615785ULL;
    v.f4 = (uint64_t)536196023722ULL;
    v.f5 = (uint64_t)581321431659ULL;
    v.f6 = (uint64_t)626446839596ULL;
    v.f7 = (uint64_t)671572247533ULL;
    return v;
}

static SU64x8 make_U64x8_2(void) {
    SU64x8 v;
    v.f0 = (uint64_t)703425476665ULL;
    v.f1 = (uint64_t)748550884602ULL;
    v.f2 = (uint64_t)793676292539ULL;
    v.f3 = (uint64_t)838801700476ULL;
    v.f4 = (uint64_t)883927108413ULL;
    v.f5 = (uint64_t)929052516350ULL;
    v.f6 = (uint64_t)974177924287ULL;
    v.f7 = (uint64_t)1019303332224ULL;
    return v;
}

static SU64x8 make_U64x8_3(void) {
    SU64x8 v;
    v.f0 = (uint64_t)1051156561356ULL;
    v.f1 = (uint64_t)1096281969293ULL;
    v.f2 = (uint64_t)1141407377230ULL;
    v.f3 = (uint64_t)1186532785167ULL;
    v.f4 = (uint64_t)1231658193104ULL;
    v.f5 = (uint64_t)1276783601041ULL;
    v.f6 = (uint64_t)1321909008978ULL;
    v.f7 = (uint64_t)1367034416915ULL;
    return v;
}

static SU64x8 make_U64x8_4(void) {
    SU64x8 v;
    v.f0 = (uint64_t)1398887646047ULL;
    v.f1 = (uint64_t)1444013053984ULL;
    v.f2 = (uint64_t)1489138461921ULL;
    v.f3 = (uint64_t)1534263869858ULL;
    v.f4 = (uint64_t)1579389277795ULL;
    v.f5 = (uint64_t)1624514685732ULL;
    v.f6 = (uint64_t)1669640093669ULL;
    v.f7 = (uint64_t)1714765501606ULL;
    return v;
}

static SU64x8 make_U64x8_5(void) {
    SU64x8 v;
    v.f0 = (uint64_t)1746618730738ULL;
    v.f1 = (uint64_t)1791744138675ULL;
    v.f2 = (uint64_t)1836869546612ULL;
    v.f3 = (uint64_t)1881994954549ULL;
    v.f4 = (uint64_t)1927120362486ULL;
    v.f5 = (uint64_t)1972245770423ULL;
    v.f6 = (uint64_t)2017371178360ULL;
    v.f7 = (uint64_t)2062496586297ULL;
    return v;
}

static SU64x8 make_U64x8_6(void) {
    SU64x8 v;
    v.f0 = (uint64_t)2094349815429ULL;
    v.f1 = (uint64_t)2139475223366ULL;
    v.f2 = (uint64_t)2184600631303ULL;
    v.f3 = (uint64_t)2229726039240ULL;
    v.f4 = (uint64_t)2274851447177ULL;
    v.f5 = (uint64_t)2319976855114ULL;
    v.f6 = (uint64_t)2365102263051ULL;
    v.f7 = (uint64_t)2410227670988ULL;
    return v;
}

static SU64x8 make_U64x8_7(void) {
    SU64x8 v;
    v.f0 = (uint64_t)2442080900120ULL;
    v.f1 = (uint64_t)2487206308057ULL;
    v.f2 = (uint64_t)2532331715994ULL;
    v.f3 = (uint64_t)2577457123931ULL;
    v.f4 = (uint64_t)2622582531868ULL;
    v.f5 = (uint64_t)2667707939805ULL;
    v.f6 = (uint64_t)2712833347742ULL;
    v.f7 = (uint64_t)2757958755679ULL;
    return v;
}

static SU64x8 make_U64x8_8(void) {
    SU64x8 v;
    v.f0 = (uint64_t)2789811984811ULL;
    v.f1 = (uint64_t)2834937392748ULL;
    v.f2 = (uint64_t)2880062800685ULL;
    v.f3 = (uint64_t)2925188208622ULL;
    v.f4 = (uint64_t)2970313616559ULL;
    v.f5 = (uint64_t)3015439024496ULL;
    v.f6 = (uint64_t)3060564432433ULL;
    v.f7 = (uint64_t)3105689840370ULL;
    return v;
}

static SU64x8 make_U64x8_9(void) {
    SU64x8 v;
    v.f0 = (uint64_t)3137543069502ULL;
    v.f1 = (uint64_t)3182668477439ULL;
    v.f2 = (uint64_t)3227793885376ULL;
    v.f3 = (uint64_t)3272919293313ULL;
    v.f4 = (uint64_t)3318044701250ULL;
    v.f5 = (uint64_t)3363170109187ULL;
    v.f6 = (uint64_t)3408295517124ULL;
    v.f7 = (uint64_t)3453420925061ULL;
    return v;
}

static SU64x8 make_U64x8_10(void) {
    SU64x8 v;
    v.f0 = (uint64_t)3485274154193ULL;
    v.f1 = (uint64_t)3530399562130ULL;
    v.f2 = (uint64_t)3575524970067ULL;
    v.f3 = (uint64_t)3620650378004ULL;
    v.f4 = (uint64_t)3665775785941ULL;
    v.f5 = (uint64_t)3710901193878ULL;
    v.f6 = (uint64_t)3756026601815ULL;
    v.f7 = (uint64_t)3801152009752ULL;
    return v;
}

static SU64x8 make_U64x8_11(void) {
    SU64x8 v;
    v.f0 = (uint64_t)3833005238884ULL;
    v.f1 = (uint64_t)3878130646821ULL;
    v.f2 = (uint64_t)3923256054758ULL;
    v.f3 = (uint64_t)3968381462695ULL;
    v.f4 = (uint64_t)4013506870632ULL;
    v.f5 = (uint64_t)4058632278569ULL;
    v.f6 = (uint64_t)4103757686506ULL;
    v.f7 = (uint64_t)4148883094443ULL;
    return v;
}

static bool same_U64x8(SU64x8 a, SU64x8 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3 && a.f4 == b.f4 && a.f5 == b.f5 && a.f6 == b.f6 && a.f7 == b.f7; }

SU64x8 hkl_named_U64x8(SU64x8 a, int32_t k);

SU64x8 c_echo_U64x8(SU64x8 a, int32_t k) {
    CHECK(same_U64x8(a, make_U64x8_1()) && k == 2, "echo U64x8 argument");
    return make_U64x8_2();
}

SU64x8 c_many1_U64x8(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SU64x8 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SU64x8 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 U64x8 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 U64x8 fractions");
    CHECK(same_U64x8(x, make_U64x8_3()), "many1 U64x8 x");
    CHECK(same_U64x8(y, make_U64x8_4()), "many1 U64x8 y");
    return make_U64x8_5();
}

SU64x8 c_many2_U64x8(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SU64x8 x, SU64x8 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 U64x8 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 U64x8 fractions");
    CHECK(same_U64x8(x, make_U64x8_6()), "many2 U64x8 x");
    CHECK(same_U64x8(y, make_U64x8_7()), "many2 U64x8 y");
    return make_U64x8_8();
}

int32_t c_call_U64x8(SU64x8 (*f)(SU64x8, int32_t)) {
    SU64x8 r = f(make_U64x8_9(), 3);
    CHECK(same_U64x8(r, make_U64x8_10()), "call U64x8 result");
    return 1;
}

int32_t c_call_many_U64x8(SU64x8 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SU64x8, double, double, double, double, double, double, double, SU64x8, int32_t)) {
    SU64x8 r = f(31, 32, 33, 34, 35, make_U64x8_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_U64x8_4(), 36);
    CHECK(same_U64x8(r, make_U64x8_11()), "call many U64x8 result");
    return 1;
}

SU64x8 (*c_get_echo_U64x8(void))(SU64x8, int32_t) { return c_echo_U64x8; }

int32_t c_named_U64x8(void) {
    SU64x8 r = hkl_named_U64x8(make_U64x8_9(), 3);
    CHECK(same_U64x8(r, make_U64x8_10()), "named U64x8 result");
    return 1;
}

static SF32 make_F32_1(void) {
    SF32 v;
    v.f0 = 34.0f;
    return v;
}

static SF32 make_F32_2(void) {
    SF32 v;
    v.f0 = -933.75f;
    return v;
}

static SF32 make_F32_3(void) {
    SF32 v;
    v.f0 = 99.5f;
    return v;
}

static SF32 make_F32_4(void) {
    SF32 v;
    v.f0 = -868.25f;
    return v;
}

static SF32 make_F32_5(void) {
    SF32 v;
    v.f0 = 165.0f;
    return v;
}

static SF32 make_F32_6(void) {
    SF32 v;
    v.f0 = -802.75f;
    return v;
}

static SF32 make_F32_7(void) {
    SF32 v;
    v.f0 = 230.5f;
    return v;
}

static SF32 make_F32_8(void) {
    SF32 v;
    v.f0 = -737.25f;
    return v;
}

static SF32 make_F32_9(void) {
    SF32 v;
    v.f0 = 296.0f;
    return v;
}

static SF32 make_F32_10(void) {
    SF32 v;
    v.f0 = -671.75f;
    return v;
}

static SF32 make_F32_11(void) {
    SF32 v;
    v.f0 = 361.5f;
    return v;
}

static bool same_F32(SF32 a, SF32 b) { return a.f0 == b.f0; }

SF32 hkl_named_F32(SF32 a, int32_t k);

SF32 c_echo_F32(SF32 a, int32_t k) {
    CHECK(same_F32(a, make_F32_1()) && k == 2, "echo F32 argument");
    return make_F32_2();
}

SF32 c_many1_F32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SF32 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SF32 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 F32 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 F32 fractions");
    CHECK(same_F32(x, make_F32_3()), "many1 F32 x");
    CHECK(same_F32(y, make_F32_4()), "many1 F32 y");
    return make_F32_5();
}

SF32 c_many2_F32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SF32 x, SF32 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 F32 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 F32 fractions");
    CHECK(same_F32(x, make_F32_6()), "many2 F32 x");
    CHECK(same_F32(y, make_F32_7()), "many2 F32 y");
    return make_F32_8();
}

int32_t c_call_F32(SF32 (*f)(SF32, int32_t)) {
    SF32 r = f(make_F32_9(), 3);
    CHECK(same_F32(r, make_F32_10()), "call F32 result");
    return 1;
}

int32_t c_call_many_F32(SF32 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SF32, double, double, double, double, double, double, double, SF32, int32_t)) {
    SF32 r = f(31, 32, 33, 34, 35, make_F32_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_F32_4(), 36);
    CHECK(same_F32(r, make_F32_11()), "call many F32 result");
    return 1;
}

SF32 (*c_get_echo_F32(void))(SF32, int32_t) { return c_echo_F32; }

int32_t c_named_F32(void) {
    SF32 r = hkl_named_F32(make_F32_9(), 3);
    CHECK(same_F32(r, make_F32_10()), "named F32 result");
    return 1;
}

static SF32x3 make_F32x3_1(void) {
    SF32x3 v;
    v.f0 = 34.0f;
    v.f1 = -962.25f;
    v.f2 = 42.5f;
    return v;
}

static SF32x3 make_F32x3_2(void) {
    SF32x3 v;
    v.f0 = -933.75f;
    v.f1 = 71.0f;
    v.f2 = -925.25f;
    return v;
}

static SF32x3 make_F32x3_3(void) {
    SF32x3 v;
    v.f0 = 99.5f;
    v.f1 = -896.75f;
    v.f2 = 108.0f;
    return v;
}

static SF32x3 make_F32x3_4(void) {
    SF32x3 v;
    v.f0 = -868.25f;
    v.f1 = 136.5f;
    v.f2 = -859.75f;
    return v;
}

static SF32x3 make_F32x3_5(void) {
    SF32x3 v;
    v.f0 = 165.0f;
    v.f1 = -831.25f;
    v.f2 = 173.5f;
    return v;
}

static SF32x3 make_F32x3_6(void) {
    SF32x3 v;
    v.f0 = -802.75f;
    v.f1 = 202.0f;
    v.f2 = -794.25f;
    return v;
}

static SF32x3 make_F32x3_7(void) {
    SF32x3 v;
    v.f0 = 230.5f;
    v.f1 = -765.75f;
    v.f2 = 239.0f;
    return v;
}

static SF32x3 make_F32x3_8(void) {
    SF32x3 v;
    v.f0 = -737.25f;
    v.f1 = 267.5f;
    v.f2 = -728.75f;
    return v;
}

static SF32x3 make_F32x3_9(void) {
    SF32x3 v;
    v.f0 = 296.0f;
    v.f1 = -700.25f;
    v.f2 = 304.5f;
    return v;
}

static SF32x3 make_F32x3_10(void) {
    SF32x3 v;
    v.f0 = -671.75f;
    v.f1 = 333.0f;
    v.f2 = -663.25f;
    return v;
}

static SF32x3 make_F32x3_11(void) {
    SF32x3 v;
    v.f0 = 361.5f;
    v.f1 = -634.75f;
    v.f2 = 370.0f;
    return v;
}

static bool same_F32x3(SF32x3 a, SF32x3 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2; }

SF32x3 hkl_named_F32x3(SF32x3 a, int32_t k);

SF32x3 c_echo_F32x3(SF32x3 a, int32_t k) {
    CHECK(same_F32x3(a, make_F32x3_1()) && k == 2, "echo F32x3 argument");
    return make_F32x3_2();
}

SF32x3 c_many1_F32x3(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SF32x3 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SF32x3 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 F32x3 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 F32x3 fractions");
    CHECK(same_F32x3(x, make_F32x3_3()), "many1 F32x3 x");
    CHECK(same_F32x3(y, make_F32x3_4()), "many1 F32x3 y");
    return make_F32x3_5();
}

SF32x3 c_many2_F32x3(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SF32x3 x, SF32x3 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 F32x3 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 F32x3 fractions");
    CHECK(same_F32x3(x, make_F32x3_6()), "many2 F32x3 x");
    CHECK(same_F32x3(y, make_F32x3_7()), "many2 F32x3 y");
    return make_F32x3_8();
}

int32_t c_call_F32x3(SF32x3 (*f)(SF32x3, int32_t)) {
    SF32x3 r = f(make_F32x3_9(), 3);
    CHECK(same_F32x3(r, make_F32x3_10()), "call F32x3 result");
    return 1;
}

int32_t c_call_many_F32x3(SF32x3 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SF32x3, double, double, double, double, double, double, double, SF32x3, int32_t)) {
    SF32x3 r = f(31, 32, 33, 34, 35, make_F32x3_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_F32x3_4(), 36);
    CHECK(same_F32x3(r, make_F32x3_11()), "call many F32x3 result");
    return 1;
}

SF32x3 (*c_get_echo_F32x3(void))(SF32x3, int32_t) { return c_echo_F32x3; }

int32_t c_named_F32x3(void) {
    SF32x3 r = hkl_named_F32x3(make_F32x3_9(), 3);
    CHECK(same_F32x3(r, make_F32x3_10()), "named F32x3 result");
    return 1;
}

static SF32x4 make_F32x4_1(void) {
    SF32x4 v;
    v.f0 = 34.0f;
    v.f1 = -962.25f;
    v.f2 = 42.5f;
    v.f3 = -953.75f;
    return v;
}

static SF32x4 make_F32x4_2(void) {
    SF32x4 v;
    v.f0 = -933.75f;
    v.f1 = 71.0f;
    v.f2 = -925.25f;
    v.f3 = 79.5f;
    return v;
}

static SF32x4 make_F32x4_3(void) {
    SF32x4 v;
    v.f0 = 99.5f;
    v.f1 = -896.75f;
    v.f2 = 108.0f;
    v.f3 = -888.25f;
    return v;
}

static SF32x4 make_F32x4_4(void) {
    SF32x4 v;
    v.f0 = -868.25f;
    v.f1 = 136.5f;
    v.f2 = -859.75f;
    v.f3 = 145.0f;
    return v;
}

static SF32x4 make_F32x4_5(void) {
    SF32x4 v;
    v.f0 = 165.0f;
    v.f1 = -831.25f;
    v.f2 = 173.5f;
    v.f3 = -822.75f;
    return v;
}

static SF32x4 make_F32x4_6(void) {
    SF32x4 v;
    v.f0 = -802.75f;
    v.f1 = 202.0f;
    v.f2 = -794.25f;
    v.f3 = 210.5f;
    return v;
}

static SF32x4 make_F32x4_7(void) {
    SF32x4 v;
    v.f0 = 230.5f;
    v.f1 = -765.75f;
    v.f2 = 239.0f;
    v.f3 = -757.25f;
    return v;
}

static SF32x4 make_F32x4_8(void) {
    SF32x4 v;
    v.f0 = -737.25f;
    v.f1 = 267.5f;
    v.f2 = -728.75f;
    v.f3 = 276.0f;
    return v;
}

static SF32x4 make_F32x4_9(void) {
    SF32x4 v;
    v.f0 = 296.0f;
    v.f1 = -700.25f;
    v.f2 = 304.5f;
    v.f3 = -691.75f;
    return v;
}

static SF32x4 make_F32x4_10(void) {
    SF32x4 v;
    v.f0 = -671.75f;
    v.f1 = 333.0f;
    v.f2 = -663.25f;
    v.f3 = 341.5f;
    return v;
}

static SF32x4 make_F32x4_11(void) {
    SF32x4 v;
    v.f0 = 361.5f;
    v.f1 = -634.75f;
    v.f2 = 370.0f;
    v.f3 = -626.25f;
    return v;
}

static bool same_F32x4(SF32x4 a, SF32x4 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3; }

SF32x4 hkl_named_F32x4(SF32x4 a, int32_t k);

SF32x4 c_echo_F32x4(SF32x4 a, int32_t k) {
    CHECK(same_F32x4(a, make_F32x4_1()) && k == 2, "echo F32x4 argument");
    return make_F32x4_2();
}

SF32x4 c_many1_F32x4(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SF32x4 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SF32x4 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 F32x4 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 F32x4 fractions");
    CHECK(same_F32x4(x, make_F32x4_3()), "many1 F32x4 x");
    CHECK(same_F32x4(y, make_F32x4_4()), "many1 F32x4 y");
    return make_F32x4_5();
}

SF32x4 c_many2_F32x4(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SF32x4 x, SF32x4 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 F32x4 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 F32x4 fractions");
    CHECK(same_F32x4(x, make_F32x4_6()), "many2 F32x4 x");
    CHECK(same_F32x4(y, make_F32x4_7()), "many2 F32x4 y");
    return make_F32x4_8();
}

int32_t c_call_F32x4(SF32x4 (*f)(SF32x4, int32_t)) {
    SF32x4 r = f(make_F32x4_9(), 3);
    CHECK(same_F32x4(r, make_F32x4_10()), "call F32x4 result");
    return 1;
}

int32_t c_call_many_F32x4(SF32x4 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SF32x4, double, double, double, double, double, double, double, SF32x4, int32_t)) {
    SF32x4 r = f(31, 32, 33, 34, 35, make_F32x4_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_F32x4_4(), 36);
    CHECK(same_F32x4(r, make_F32x4_11()), "call many F32x4 result");
    return 1;
}

SF32x4 (*c_get_echo_F32x4(void))(SF32x4, int32_t) { return c_echo_F32x4; }

int32_t c_named_F32x4(void) {
    SF32x4 r = hkl_named_F32x4(make_F32x4_9(), 3);
    CHECK(same_F32x4(r, make_F32x4_10()), "named F32x4 result");
    return 1;
}

static SF32x5 make_F32x5_1(void) {
    SF32x5 v;
    v.f0 = 34.0f;
    v.f1 = -962.25f;
    v.f2 = 42.5f;
    v.f3 = -953.75f;
    v.f4 = 51.0f;
    return v;
}

static SF32x5 make_F32x5_2(void) {
    SF32x5 v;
    v.f0 = -933.75f;
    v.f1 = 71.0f;
    v.f2 = -925.25f;
    v.f3 = 79.5f;
    v.f4 = -916.75f;
    return v;
}

static SF32x5 make_F32x5_3(void) {
    SF32x5 v;
    v.f0 = 99.5f;
    v.f1 = -896.75f;
    v.f2 = 108.0f;
    v.f3 = -888.25f;
    v.f4 = 116.5f;
    return v;
}

static SF32x5 make_F32x5_4(void) {
    SF32x5 v;
    v.f0 = -868.25f;
    v.f1 = 136.5f;
    v.f2 = -859.75f;
    v.f3 = 145.0f;
    v.f4 = -851.25f;
    return v;
}

static SF32x5 make_F32x5_5(void) {
    SF32x5 v;
    v.f0 = 165.0f;
    v.f1 = -831.25f;
    v.f2 = 173.5f;
    v.f3 = -822.75f;
    v.f4 = 182.0f;
    return v;
}

static SF32x5 make_F32x5_6(void) {
    SF32x5 v;
    v.f0 = -802.75f;
    v.f1 = 202.0f;
    v.f2 = -794.25f;
    v.f3 = 210.5f;
    v.f4 = -785.75f;
    return v;
}

static SF32x5 make_F32x5_7(void) {
    SF32x5 v;
    v.f0 = 230.5f;
    v.f1 = -765.75f;
    v.f2 = 239.0f;
    v.f3 = -757.25f;
    v.f4 = 247.5f;
    return v;
}

static SF32x5 make_F32x5_8(void) {
    SF32x5 v;
    v.f0 = -737.25f;
    v.f1 = 267.5f;
    v.f2 = -728.75f;
    v.f3 = 276.0f;
    v.f4 = -720.25f;
    return v;
}

static SF32x5 make_F32x5_9(void) {
    SF32x5 v;
    v.f0 = 296.0f;
    v.f1 = -700.25f;
    v.f2 = 304.5f;
    v.f3 = -691.75f;
    v.f4 = 313.0f;
    return v;
}

static SF32x5 make_F32x5_10(void) {
    SF32x5 v;
    v.f0 = -671.75f;
    v.f1 = 333.0f;
    v.f2 = -663.25f;
    v.f3 = 341.5f;
    v.f4 = -654.75f;
    return v;
}

static SF32x5 make_F32x5_11(void) {
    SF32x5 v;
    v.f0 = 361.5f;
    v.f1 = -634.75f;
    v.f2 = 370.0f;
    v.f3 = -626.25f;
    v.f4 = 378.5f;
    return v;
}

static bool same_F32x5(SF32x5 a, SF32x5 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3 && a.f4 == b.f4; }

SF32x5 hkl_named_F32x5(SF32x5 a, int32_t k);

SF32x5 c_echo_F32x5(SF32x5 a, int32_t k) {
    CHECK(same_F32x5(a, make_F32x5_1()) && k == 2, "echo F32x5 argument");
    return make_F32x5_2();
}

SF32x5 c_many1_F32x5(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SF32x5 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SF32x5 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 F32x5 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 F32x5 fractions");
    CHECK(same_F32x5(x, make_F32x5_3()), "many1 F32x5 x");
    CHECK(same_F32x5(y, make_F32x5_4()), "many1 F32x5 y");
    return make_F32x5_5();
}

SF32x5 c_many2_F32x5(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SF32x5 x, SF32x5 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 F32x5 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 F32x5 fractions");
    CHECK(same_F32x5(x, make_F32x5_6()), "many2 F32x5 x");
    CHECK(same_F32x5(y, make_F32x5_7()), "many2 F32x5 y");
    return make_F32x5_8();
}

int32_t c_call_F32x5(SF32x5 (*f)(SF32x5, int32_t)) {
    SF32x5 r = f(make_F32x5_9(), 3);
    CHECK(same_F32x5(r, make_F32x5_10()), "call F32x5 result");
    return 1;
}

int32_t c_call_many_F32x5(SF32x5 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SF32x5, double, double, double, double, double, double, double, SF32x5, int32_t)) {
    SF32x5 r = f(31, 32, 33, 34, 35, make_F32x5_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_F32x5_4(), 36);
    CHECK(same_F32x5(r, make_F32x5_11()), "call many F32x5 result");
    return 1;
}

SF32x5 (*c_get_echo_F32x5(void))(SF32x5, int32_t) { return c_echo_F32x5; }

int32_t c_named_F32x5(void) {
    SF32x5 r = hkl_named_F32x5(make_F32x5_9(), 3);
    CHECK(same_F32x5(r, make_F32x5_10()), "named F32x5 result");
    return 1;
}

static SF64x2 make_F64x2_1(void) {
    SF64x2 v;
    v.f0 = 34.0;
    v.f1 = -962.25;
    return v;
}

static SF64x2 make_F64x2_2(void) {
    SF64x2 v;
    v.f0 = -933.75;
    v.f1 = 71.0;
    return v;
}

static SF64x2 make_F64x2_3(void) {
    SF64x2 v;
    v.f0 = 99.5;
    v.f1 = -896.75;
    return v;
}

static SF64x2 make_F64x2_4(void) {
    SF64x2 v;
    v.f0 = -868.25;
    v.f1 = 136.5;
    return v;
}

static SF64x2 make_F64x2_5(void) {
    SF64x2 v;
    v.f0 = 165.0;
    v.f1 = -831.25;
    return v;
}

static SF64x2 make_F64x2_6(void) {
    SF64x2 v;
    v.f0 = -802.75;
    v.f1 = 202.0;
    return v;
}

static SF64x2 make_F64x2_7(void) {
    SF64x2 v;
    v.f0 = 230.5;
    v.f1 = -765.75;
    return v;
}

static SF64x2 make_F64x2_8(void) {
    SF64x2 v;
    v.f0 = -737.25;
    v.f1 = 267.5;
    return v;
}

static SF64x2 make_F64x2_9(void) {
    SF64x2 v;
    v.f0 = 296.0;
    v.f1 = -700.25;
    return v;
}

static SF64x2 make_F64x2_10(void) {
    SF64x2 v;
    v.f0 = -671.75;
    v.f1 = 333.0;
    return v;
}

static SF64x2 make_F64x2_11(void) {
    SF64x2 v;
    v.f0 = 361.5;
    v.f1 = -634.75;
    return v;
}

static bool same_F64x2(SF64x2 a, SF64x2 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SF64x2 hkl_named_F64x2(SF64x2 a, int32_t k);

SF64x2 c_echo_F64x2(SF64x2 a, int32_t k) {
    CHECK(same_F64x2(a, make_F64x2_1()) && k == 2, "echo F64x2 argument");
    return make_F64x2_2();
}

SF64x2 c_many1_F64x2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SF64x2 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SF64x2 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 F64x2 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 F64x2 fractions");
    CHECK(same_F64x2(x, make_F64x2_3()), "many1 F64x2 x");
    CHECK(same_F64x2(y, make_F64x2_4()), "many1 F64x2 y");
    return make_F64x2_5();
}

SF64x2 c_many2_F64x2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SF64x2 x, SF64x2 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 F64x2 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 F64x2 fractions");
    CHECK(same_F64x2(x, make_F64x2_6()), "many2 F64x2 x");
    CHECK(same_F64x2(y, make_F64x2_7()), "many2 F64x2 y");
    return make_F64x2_8();
}

int32_t c_call_F64x2(SF64x2 (*f)(SF64x2, int32_t)) {
    SF64x2 r = f(make_F64x2_9(), 3);
    CHECK(same_F64x2(r, make_F64x2_10()), "call F64x2 result");
    return 1;
}

int32_t c_call_many_F64x2(SF64x2 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SF64x2, double, double, double, double, double, double, double, SF64x2, int32_t)) {
    SF64x2 r = f(31, 32, 33, 34, 35, make_F64x2_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_F64x2_4(), 36);
    CHECK(same_F64x2(r, make_F64x2_11()), "call many F64x2 result");
    return 1;
}

SF64x2 (*c_get_echo_F64x2(void))(SF64x2, int32_t) { return c_echo_F64x2; }

int32_t c_named_F64x2(void) {
    SF64x2 r = hkl_named_F64x2(make_F64x2_9(), 3);
    CHECK(same_F64x2(r, make_F64x2_10()), "named F64x2 result");
    return 1;
}

static SF64x4 make_F64x4_1(void) {
    SF64x4 v;
    v.f0 = 34.0;
    v.f1 = -962.25;
    v.f2 = 42.5;
    v.f3 = -953.75;
    return v;
}

static SF64x4 make_F64x4_2(void) {
    SF64x4 v;
    v.f0 = -933.75;
    v.f1 = 71.0;
    v.f2 = -925.25;
    v.f3 = 79.5;
    return v;
}

static SF64x4 make_F64x4_3(void) {
    SF64x4 v;
    v.f0 = 99.5;
    v.f1 = -896.75;
    v.f2 = 108.0;
    v.f3 = -888.25;
    return v;
}

static SF64x4 make_F64x4_4(void) {
    SF64x4 v;
    v.f0 = -868.25;
    v.f1 = 136.5;
    v.f2 = -859.75;
    v.f3 = 145.0;
    return v;
}

static SF64x4 make_F64x4_5(void) {
    SF64x4 v;
    v.f0 = 165.0;
    v.f1 = -831.25;
    v.f2 = 173.5;
    v.f3 = -822.75;
    return v;
}

static SF64x4 make_F64x4_6(void) {
    SF64x4 v;
    v.f0 = -802.75;
    v.f1 = 202.0;
    v.f2 = -794.25;
    v.f3 = 210.5;
    return v;
}

static SF64x4 make_F64x4_7(void) {
    SF64x4 v;
    v.f0 = 230.5;
    v.f1 = -765.75;
    v.f2 = 239.0;
    v.f3 = -757.25;
    return v;
}

static SF64x4 make_F64x4_8(void) {
    SF64x4 v;
    v.f0 = -737.25;
    v.f1 = 267.5;
    v.f2 = -728.75;
    v.f3 = 276.0;
    return v;
}

static SF64x4 make_F64x4_9(void) {
    SF64x4 v;
    v.f0 = 296.0;
    v.f1 = -700.25;
    v.f2 = 304.5;
    v.f3 = -691.75;
    return v;
}

static SF64x4 make_F64x4_10(void) {
    SF64x4 v;
    v.f0 = -671.75;
    v.f1 = 333.0;
    v.f2 = -663.25;
    v.f3 = 341.5;
    return v;
}

static SF64x4 make_F64x4_11(void) {
    SF64x4 v;
    v.f0 = 361.5;
    v.f1 = -634.75;
    v.f2 = 370.0;
    v.f3 = -626.25;
    return v;
}

static bool same_F64x4(SF64x4 a, SF64x4 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3; }

SF64x4 hkl_named_F64x4(SF64x4 a, int32_t k);

SF64x4 c_echo_F64x4(SF64x4 a, int32_t k) {
    CHECK(same_F64x4(a, make_F64x4_1()) && k == 2, "echo F64x4 argument");
    return make_F64x4_2();
}

SF64x4 c_many1_F64x4(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SF64x4 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SF64x4 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 F64x4 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 F64x4 fractions");
    CHECK(same_F64x4(x, make_F64x4_3()), "many1 F64x4 x");
    CHECK(same_F64x4(y, make_F64x4_4()), "many1 F64x4 y");
    return make_F64x4_5();
}

SF64x4 c_many2_F64x4(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SF64x4 x, SF64x4 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 F64x4 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 F64x4 fractions");
    CHECK(same_F64x4(x, make_F64x4_6()), "many2 F64x4 x");
    CHECK(same_F64x4(y, make_F64x4_7()), "many2 F64x4 y");
    return make_F64x4_8();
}

int32_t c_call_F64x4(SF64x4 (*f)(SF64x4, int32_t)) {
    SF64x4 r = f(make_F64x4_9(), 3);
    CHECK(same_F64x4(r, make_F64x4_10()), "call F64x4 result");
    return 1;
}

int32_t c_call_many_F64x4(SF64x4 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SF64x4, double, double, double, double, double, double, double, SF64x4, int32_t)) {
    SF64x4 r = f(31, 32, 33, 34, 35, make_F64x4_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_F64x4_4(), 36);
    CHECK(same_F64x4(r, make_F64x4_11()), "call many F64x4 result");
    return 1;
}

SF64x4 (*c_get_echo_F64x4(void))(SF64x4, int32_t) { return c_echo_F64x4; }

int32_t c_named_F64x4(void) {
    SF64x4 r = hkl_named_F64x4(make_F64x4_9(), 3);
    CHECK(same_F64x4(r, make_F64x4_10()), "named F64x4 result");
    return 1;
}

static SF32F64 make_F32F64_1(void) {
    SF32F64 v;
    v.f0 = 34.0f;
    v.f1 = -962.25;
    return v;
}

static SF32F64 make_F32F64_2(void) {
    SF32F64 v;
    v.f0 = -933.75f;
    v.f1 = 71.0;
    return v;
}

static SF32F64 make_F32F64_3(void) {
    SF32F64 v;
    v.f0 = 99.5f;
    v.f1 = -896.75;
    return v;
}

static SF32F64 make_F32F64_4(void) {
    SF32F64 v;
    v.f0 = -868.25f;
    v.f1 = 136.5;
    return v;
}

static SF32F64 make_F32F64_5(void) {
    SF32F64 v;
    v.f0 = 165.0f;
    v.f1 = -831.25;
    return v;
}

static SF32F64 make_F32F64_6(void) {
    SF32F64 v;
    v.f0 = -802.75f;
    v.f1 = 202.0;
    return v;
}

static SF32F64 make_F32F64_7(void) {
    SF32F64 v;
    v.f0 = 230.5f;
    v.f1 = -765.75;
    return v;
}

static SF32F64 make_F32F64_8(void) {
    SF32F64 v;
    v.f0 = -737.25f;
    v.f1 = 267.5;
    return v;
}

static SF32F64 make_F32F64_9(void) {
    SF32F64 v;
    v.f0 = 296.0f;
    v.f1 = -700.25;
    return v;
}

static SF32F64 make_F32F64_10(void) {
    SF32F64 v;
    v.f0 = -671.75f;
    v.f1 = 333.0;
    return v;
}

static SF32F64 make_F32F64_11(void) {
    SF32F64 v;
    v.f0 = 361.5f;
    v.f1 = -634.75;
    return v;
}

static bool same_F32F64(SF32F64 a, SF32F64 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SF32F64 hkl_named_F32F64(SF32F64 a, int32_t k);

SF32F64 c_echo_F32F64(SF32F64 a, int32_t k) {
    CHECK(same_F32F64(a, make_F32F64_1()) && k == 2, "echo F32F64 argument");
    return make_F32F64_2();
}

SF32F64 c_many1_F32F64(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SF32F64 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SF32F64 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 F32F64 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 F32F64 fractions");
    CHECK(same_F32F64(x, make_F32F64_3()), "many1 F32F64 x");
    CHECK(same_F32F64(y, make_F32F64_4()), "many1 F32F64 y");
    return make_F32F64_5();
}

SF32F64 c_many2_F32F64(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SF32F64 x, SF32F64 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 F32F64 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 F32F64 fractions");
    CHECK(same_F32F64(x, make_F32F64_6()), "many2 F32F64 x");
    CHECK(same_F32F64(y, make_F32F64_7()), "many2 F32F64 y");
    return make_F32F64_8();
}

int32_t c_call_F32F64(SF32F64 (*f)(SF32F64, int32_t)) {
    SF32F64 r = f(make_F32F64_9(), 3);
    CHECK(same_F32F64(r, make_F32F64_10()), "call F32F64 result");
    return 1;
}

int32_t c_call_many_F32F64(SF32F64 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SF32F64, double, double, double, double, double, double, double, SF32F64, int32_t)) {
    SF32F64 r = f(31, 32, 33, 34, 35, make_F32F64_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_F32F64_4(), 36);
    CHECK(same_F32F64(r, make_F32F64_11()), "call many F32F64 result");
    return 1;
}

SF32F64 (*c_get_echo_F32F64(void))(SF32F64, int32_t) { return c_echo_F32F64; }

int32_t c_named_F32F64(void) {
    SF32F64 r = hkl_named_F32F64(make_F32F64_9(), 3);
    CHECK(same_F32F64(r, make_F32F64_10()), "named F32F64 result");
    return 1;
}

static SV2V2 make_V2V2_1(void) {
    SV2V2 v;
    v.f0.f0 = 34.0f;
    v.f0.f1 = -962.25f;
    v.f1.f0 = 42.5f;
    v.f1.f1 = -953.75f;
    return v;
}

static SV2V2 make_V2V2_2(void) {
    SV2V2 v;
    v.f0.f0 = -933.75f;
    v.f0.f1 = 71.0f;
    v.f1.f0 = -925.25f;
    v.f1.f1 = 79.5f;
    return v;
}

static SV2V2 make_V2V2_3(void) {
    SV2V2 v;
    v.f0.f0 = 99.5f;
    v.f0.f1 = -896.75f;
    v.f1.f0 = 108.0f;
    v.f1.f1 = -888.25f;
    return v;
}

static SV2V2 make_V2V2_4(void) {
    SV2V2 v;
    v.f0.f0 = -868.25f;
    v.f0.f1 = 136.5f;
    v.f1.f0 = -859.75f;
    v.f1.f1 = 145.0f;
    return v;
}

static SV2V2 make_V2V2_5(void) {
    SV2V2 v;
    v.f0.f0 = 165.0f;
    v.f0.f1 = -831.25f;
    v.f1.f0 = 173.5f;
    v.f1.f1 = -822.75f;
    return v;
}

static SV2V2 make_V2V2_6(void) {
    SV2V2 v;
    v.f0.f0 = -802.75f;
    v.f0.f1 = 202.0f;
    v.f1.f0 = -794.25f;
    v.f1.f1 = 210.5f;
    return v;
}

static SV2V2 make_V2V2_7(void) {
    SV2V2 v;
    v.f0.f0 = 230.5f;
    v.f0.f1 = -765.75f;
    v.f1.f0 = 239.0f;
    v.f1.f1 = -757.25f;
    return v;
}

static SV2V2 make_V2V2_8(void) {
    SV2V2 v;
    v.f0.f0 = -737.25f;
    v.f0.f1 = 267.5f;
    v.f1.f0 = -728.75f;
    v.f1.f1 = 276.0f;
    return v;
}

static SV2V2 make_V2V2_9(void) {
    SV2V2 v;
    v.f0.f0 = 296.0f;
    v.f0.f1 = -700.25f;
    v.f1.f0 = 304.5f;
    v.f1.f1 = -691.75f;
    return v;
}

static SV2V2 make_V2V2_10(void) {
    SV2V2 v;
    v.f0.f0 = -671.75f;
    v.f0.f1 = 333.0f;
    v.f1.f0 = -663.25f;
    v.f1.f1 = 341.5f;
    return v;
}

static SV2V2 make_V2V2_11(void) {
    SV2V2 v;
    v.f0.f0 = 361.5f;
    v.f0.f1 = -634.75f;
    v.f1.f0 = 370.0f;
    v.f1.f1 = -626.25f;
    return v;
}

static bool same_V2V2(SV2V2 a, SV2V2 b) { return a.f0.f0 == b.f0.f0 && a.f0.f1 == b.f0.f1 && a.f1.f0 == b.f1.f0 && a.f1.f1 == b.f1.f1; }

SV2V2 hkl_named_V2V2(SV2V2 a, int32_t k);

SV2V2 c_echo_V2V2(SV2V2 a, int32_t k) {
    CHECK(same_V2V2(a, make_V2V2_1()) && k == 2, "echo V2V2 argument");
    return make_V2V2_2();
}

SV2V2 c_many1_V2V2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SV2V2 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SV2V2 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 V2V2 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 V2V2 fractions");
    CHECK(same_V2V2(x, make_V2V2_3()), "many1 V2V2 x");
    CHECK(same_V2V2(y, make_V2V2_4()), "many1 V2V2 y");
    return make_V2V2_5();
}

SV2V2 c_many2_V2V2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SV2V2 x, SV2V2 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 V2V2 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 V2V2 fractions");
    CHECK(same_V2V2(x, make_V2V2_6()), "many2 V2V2 x");
    CHECK(same_V2V2(y, make_V2V2_7()), "many2 V2V2 y");
    return make_V2V2_8();
}

int32_t c_call_V2V2(SV2V2 (*f)(SV2V2, int32_t)) {
    SV2V2 r = f(make_V2V2_9(), 3);
    CHECK(same_V2V2(r, make_V2V2_10()), "call V2V2 result");
    return 1;
}

int32_t c_call_many_V2V2(SV2V2 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SV2V2, double, double, double, double, double, double, double, SV2V2, int32_t)) {
    SV2V2 r = f(31, 32, 33, 34, 35, make_V2V2_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_V2V2_4(), 36);
    CHECK(same_V2V2(r, make_V2V2_11()), "call many V2V2 result");
    return 1;
}

SV2V2 (*c_get_echo_V2V2(void))(SV2V2, int32_t) { return c_echo_V2V2; }

int32_t c_named_V2V2(void) {
    SV2V2 r = hkl_named_V2V2(make_V2V2_9(), 3);
    CHECK(same_V2V2(r, make_V2V2_10()), "named V2V2 result");
    return 1;
}

static SI32F32 make_I32F32_1(void) {
    SI32F32 v;
    v.f0 = (int32_t)(134);
    v.f1 = -962.25f;
    return v;
}

static SI32F32 make_I32F32_2(void) {
    SI32F32 v;
    v.f0 = (int32_t)(265);
    v.f1 = 71.0f;
    return v;
}

static SI32F32 make_I32F32_3(void) {
    SI32F32 v;
    v.f0 = (int32_t)(-396);
    v.f1 = -896.75f;
    return v;
}

static SI32F32 make_I32F32_4(void) {
    SI32F32 v;
    v.f0 = (int32_t)(527);
    v.f1 = 136.5f;
    return v;
}

static SI32F32 make_I32F32_5(void) {
    SI32F32 v;
    v.f0 = (int32_t)(658);
    v.f1 = -831.25f;
    return v;
}

static SI32F32 make_I32F32_6(void) {
    SI32F32 v;
    v.f0 = (int32_t)(-789);
    v.f1 = 202.0f;
    return v;
}

static SI32F32 make_I32F32_7(void) {
    SI32F32 v;
    v.f0 = (int32_t)(920);
    v.f1 = -765.75f;
    return v;
}

static SI32F32 make_I32F32_8(void) {
    SI32F32 v;
    v.f0 = (int32_t)(1051);
    v.f1 = 267.5f;
    return v;
}

static SI32F32 make_I32F32_9(void) {
    SI32F32 v;
    v.f0 = (int32_t)(-1182);
    v.f1 = -700.25f;
    return v;
}

static SI32F32 make_I32F32_10(void) {
    SI32F32 v;
    v.f0 = (int32_t)(1313);
    v.f1 = 333.0f;
    return v;
}

static SI32F32 make_I32F32_11(void) {
    SI32F32 v;
    v.f0 = (int32_t)(1444);
    v.f1 = -634.75f;
    return v;
}

static bool same_I32F32(SI32F32 a, SI32F32 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SI32F32 hkl_named_I32F32(SI32F32 a, int32_t k);

SI32F32 c_echo_I32F32(SI32F32 a, int32_t k) {
    CHECK(same_I32F32(a, make_I32F32_1()) && k == 2, "echo I32F32 argument");
    return make_I32F32_2();
}

SI32F32 c_many1_I32F32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SI32F32 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SI32F32 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 I32F32 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 I32F32 fractions");
    CHECK(same_I32F32(x, make_I32F32_3()), "many1 I32F32 x");
    CHECK(same_I32F32(y, make_I32F32_4()), "many1 I32F32 y");
    return make_I32F32_5();
}

SI32F32 c_many2_I32F32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SI32F32 x, SI32F32 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 I32F32 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 I32F32 fractions");
    CHECK(same_I32F32(x, make_I32F32_6()), "many2 I32F32 x");
    CHECK(same_I32F32(y, make_I32F32_7()), "many2 I32F32 y");
    return make_I32F32_8();
}

int32_t c_call_I32F32(SI32F32 (*f)(SI32F32, int32_t)) {
    SI32F32 r = f(make_I32F32_9(), 3);
    CHECK(same_I32F32(r, make_I32F32_10()), "call I32F32 result");
    return 1;
}

int32_t c_call_many_I32F32(SI32F32 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SI32F32, double, double, double, double, double, double, double, SI32F32, int32_t)) {
    SI32F32 r = f(31, 32, 33, 34, 35, make_I32F32_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_I32F32_4(), 36);
    CHECK(same_I32F32(r, make_I32F32_11()), "call many I32F32 result");
    return 1;
}

SI32F32 (*c_get_echo_I32F32(void))(SI32F32, int32_t) { return c_echo_I32F32; }

int32_t c_named_I32F32(void) {
    SI32F32 r = hkl_named_I32F32(make_I32F32_9(), 3);
    CHECK(same_I32F32(r, make_I32F32_10()), "named I32F32 result");
    return 1;
}

static SF64I32 make_F64I32_1(void) {
    SF64I32 v;
    v.f0 = 34.0;
    v.f1 = (int32_t)(151);
    return v;
}

static SF64I32 make_F64I32_2(void) {
    SF64I32 v;
    v.f0 = -933.75;
    v.f1 = (int32_t)(-282);
    return v;
}

static SF64I32 make_F64I32_3(void) {
    SF64I32 v;
    v.f0 = 99.5;
    v.f1 = (int32_t)(413);
    return v;
}

static SF64I32 make_F64I32_4(void) {
    SF64I32 v;
    v.f0 = -868.25;
    v.f1 = (int32_t)(544);
    return v;
}

static SF64I32 make_F64I32_5(void) {
    SF64I32 v;
    v.f0 = 165.0;
    v.f1 = (int32_t)(-675);
    return v;
}

static SF64I32 make_F64I32_6(void) {
    SF64I32 v;
    v.f0 = -802.75;
    v.f1 = (int32_t)(806);
    return v;
}

static SF64I32 make_F64I32_7(void) {
    SF64I32 v;
    v.f0 = 230.5;
    v.f1 = (int32_t)(937);
    return v;
}

static SF64I32 make_F64I32_8(void) {
    SF64I32 v;
    v.f0 = -737.25;
    v.f1 = (int32_t)(-1068);
    return v;
}

static SF64I32 make_F64I32_9(void) {
    SF64I32 v;
    v.f0 = 296.0;
    v.f1 = (int32_t)(1199);
    return v;
}

static SF64I32 make_F64I32_10(void) {
    SF64I32 v;
    v.f0 = -671.75;
    v.f1 = (int32_t)(1330);
    return v;
}

static SF64I32 make_F64I32_11(void) {
    SF64I32 v;
    v.f0 = 361.5;
    v.f1 = (int32_t)(-1461);
    return v;
}

static bool same_F64I32(SF64I32 a, SF64I32 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SF64I32 hkl_named_F64I32(SF64I32 a, int32_t k);

SF64I32 c_echo_F64I32(SF64I32 a, int32_t k) {
    CHECK(same_F64I32(a, make_F64I32_1()) && k == 2, "echo F64I32 argument");
    return make_F64I32_2();
}

SF64I32 c_many1_F64I32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SF64I32 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SF64I32 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 F64I32 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 F64I32 fractions");
    CHECK(same_F64I32(x, make_F64I32_3()), "many1 F64I32 x");
    CHECK(same_F64I32(y, make_F64I32_4()), "many1 F64I32 y");
    return make_F64I32_5();
}

SF64I32 c_many2_F64I32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SF64I32 x, SF64I32 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 F64I32 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 F64I32 fractions");
    CHECK(same_F64I32(x, make_F64I32_6()), "many2 F64I32 x");
    CHECK(same_F64I32(y, make_F64I32_7()), "many2 F64I32 y");
    return make_F64I32_8();
}

int32_t c_call_F64I32(SF64I32 (*f)(SF64I32, int32_t)) {
    SF64I32 r = f(make_F64I32_9(), 3);
    CHECK(same_F64I32(r, make_F64I32_10()), "call F64I32 result");
    return 1;
}

int32_t c_call_many_F64I32(SF64I32 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SF64I32, double, double, double, double, double, double, double, SF64I32, int32_t)) {
    SF64I32 r = f(31, 32, 33, 34, 35, make_F64I32_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_F64I32_4(), 36);
    CHECK(same_F64I32(r, make_F64I32_11()), "call many F64I32 result");
    return 1;
}

SF64I32 (*c_get_echo_F64I32(void))(SF64I32, int32_t) { return c_echo_F64I32; }

int32_t c_named_F64I32(void) {
    SF64I32 r = hkl_named_F64I32(make_F64I32_9(), 3);
    CHECK(same_F64I32(r, make_F64I32_10()), "named F64I32 result");
    return 1;
}

static SPI32 make_PI32_1(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)548864ULL;
    v.f1 = (int32_t)(151);
    return v;
}

static SPI32 make_PI32_2(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)1085440ULL;
    v.f1 = (int32_t)(-282);
    return v;
}

static SPI32 make_PI32_3(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)1622016ULL;
    v.f1 = (int32_t)(413);
    return v;
}

static SPI32 make_PI32_4(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)2158592ULL;
    v.f1 = (int32_t)(544);
    return v;
}

static SPI32 make_PI32_5(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)2695168ULL;
    v.f1 = (int32_t)(-675);
    return v;
}

static SPI32 make_PI32_6(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)3231744ULL;
    v.f1 = (int32_t)(806);
    return v;
}

static SPI32 make_PI32_7(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)3768320ULL;
    v.f1 = (int32_t)(937);
    return v;
}

static SPI32 make_PI32_8(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)4304896ULL;
    v.f1 = (int32_t)(-1068);
    return v;
}

static SPI32 make_PI32_9(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)4841472ULL;
    v.f1 = (int32_t)(1199);
    return v;
}

static SPI32 make_PI32_10(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)5378048ULL;
    v.f1 = (int32_t)(1330);
    return v;
}

static SPI32 make_PI32_11(void) {
    SPI32 v;
    v.f0 = (void*)(uintptr_t)5914624ULL;
    v.f1 = (int32_t)(-1461);
    return v;
}

static bool same_PI32(SPI32 a, SPI32 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SPI32 hkl_named_PI32(SPI32 a, int32_t k);

SPI32 c_echo_PI32(SPI32 a, int32_t k) {
    CHECK(same_PI32(a, make_PI32_1()) && k == 2, "echo PI32 argument");
    return make_PI32_2();
}

SPI32 c_many1_PI32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SPI32 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SPI32 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 PI32 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 PI32 fractions");
    CHECK(same_PI32(x, make_PI32_3()), "many1 PI32 x");
    CHECK(same_PI32(y, make_PI32_4()), "many1 PI32 y");
    return make_PI32_5();
}

SPI32 c_many2_PI32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SPI32 x, SPI32 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 PI32 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 PI32 fractions");
    CHECK(same_PI32(x, make_PI32_6()), "many2 PI32 x");
    CHECK(same_PI32(y, make_PI32_7()), "many2 PI32 y");
    return make_PI32_8();
}

int32_t c_call_PI32(SPI32 (*f)(SPI32, int32_t)) {
    SPI32 r = f(make_PI32_9(), 3);
    CHECK(same_PI32(r, make_PI32_10()), "call PI32 result");
    return 1;
}

int32_t c_call_many_PI32(SPI32 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SPI32, double, double, double, double, double, double, double, SPI32, int32_t)) {
    SPI32 r = f(31, 32, 33, 34, 35, make_PI32_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_PI32_4(), 36);
    CHECK(same_PI32(r, make_PI32_11()), "call many PI32 result");
    return 1;
}

SPI32 (*c_get_echo_PI32(void))(SPI32, int32_t) { return c_echo_PI32; }

int32_t c_named_PI32(void) {
    SPI32 r = hkl_named_PI32(make_PI32_9(), 3);
    CHECK(same_PI32(r, make_PI32_10()), "named PI32 result");
    return 1;
}

static SBP make_BP_1(void) {
    SBP v;
    v.f0 = true;
    v.f1 = (void*)(uintptr_t)618504ULL;
    return v;
}

static SBP make_BP_2(void) {
    SBP v;
    v.f0 = false;
    v.f1 = (void*)(uintptr_t)1155080ULL;
    return v;
}

static SBP make_BP_3(void) {
    SBP v;
    v.f0 = true;
    v.f1 = (void*)(uintptr_t)1691656ULL;
    return v;
}

static SBP make_BP_4(void) {
    SBP v;
    v.f0 = false;
    v.f1 = (void*)(uintptr_t)2228232ULL;
    return v;
}

static SBP make_BP_5(void) {
    SBP v;
    v.f0 = true;
    v.f1 = (void*)(uintptr_t)2764808ULL;
    return v;
}

static SBP make_BP_6(void) {
    SBP v;
    v.f0 = false;
    v.f1 = (void*)(uintptr_t)3301384ULL;
    return v;
}

static SBP make_BP_7(void) {
    SBP v;
    v.f0 = true;
    v.f1 = (void*)(uintptr_t)3837960ULL;
    return v;
}

static SBP make_BP_8(void) {
    SBP v;
    v.f0 = false;
    v.f1 = (void*)(uintptr_t)4374536ULL;
    return v;
}

static SBP make_BP_9(void) {
    SBP v;
    v.f0 = true;
    v.f1 = (void*)(uintptr_t)4911112ULL;
    return v;
}

static SBP make_BP_10(void) {
    SBP v;
    v.f0 = false;
    v.f1 = (void*)(uintptr_t)5447688ULL;
    return v;
}

static SBP make_BP_11(void) {
    SBP v;
    v.f0 = true;
    v.f1 = (void*)(uintptr_t)5984264ULL;
    return v;
}

static bool same_BP(SBP a, SBP b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SBP hkl_named_BP(SBP a, int32_t k);

SBP c_echo_BP(SBP a, int32_t k) {
    CHECK(same_BP(a, make_BP_1()) && k == 2, "echo BP argument");
    return make_BP_2();
}

SBP c_many1_BP(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SBP x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SBP y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 BP numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 BP fractions");
    CHECK(same_BP(x, make_BP_3()), "many1 BP x");
    CHECK(same_BP(y, make_BP_4()), "many1 BP y");
    return make_BP_5();
}

SBP c_many2_BP(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SBP x, SBP y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 BP numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 BP fractions");
    CHECK(same_BP(x, make_BP_6()), "many2 BP x");
    CHECK(same_BP(y, make_BP_7()), "many2 BP y");
    return make_BP_8();
}

int32_t c_call_BP(SBP (*f)(SBP, int32_t)) {
    SBP r = f(make_BP_9(), 3);
    CHECK(same_BP(r, make_BP_10()), "call BP result");
    return 1;
}

int32_t c_call_many_BP(SBP (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SBP, double, double, double, double, double, double, double, SBP, int32_t)) {
    SBP r = f(31, 32, 33, 34, 35, make_BP_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_BP_4(), 36);
    CHECK(same_BP(r, make_BP_11()), "call many BP result");
    return 1;
}

SBP (*c_get_echo_BP(void))(SBP, int32_t) { return c_echo_BP; }

int32_t c_named_BP(void) {
    SBP r = hkl_named_BP(make_BP_9(), 3);
    CHECK(same_BP(r, make_BP_10()), "named BP result");
    return 1;
}

static SB3 make_B3_1(void) {
    SB3 v;
    v.f0 = true;
    v.f1 = false;
    v.f2 = true;
    return v;
}

static SB3 make_B3_2(void) {
    SB3 v;
    v.f0 = false;
    v.f1 = true;
    v.f2 = false;
    return v;
}

static SB3 make_B3_3(void) {
    SB3 v;
    v.f0 = true;
    v.f1 = false;
    v.f2 = true;
    return v;
}

static SB3 make_B3_4(void) {
    SB3 v;
    v.f0 = false;
    v.f1 = true;
    v.f2 = false;
    return v;
}

static SB3 make_B3_5(void) {
    SB3 v;
    v.f0 = true;
    v.f1 = false;
    v.f2 = true;
    return v;
}

static SB3 make_B3_6(void) {
    SB3 v;
    v.f0 = false;
    v.f1 = true;
    v.f2 = false;
    return v;
}

static SB3 make_B3_7(void) {
    SB3 v;
    v.f0 = true;
    v.f1 = false;
    v.f2 = true;
    return v;
}

static SB3 make_B3_8(void) {
    SB3 v;
    v.f0 = false;
    v.f1 = true;
    v.f2 = false;
    return v;
}

static SB3 make_B3_9(void) {
    SB3 v;
    v.f0 = true;
    v.f1 = false;
    v.f2 = true;
    return v;
}

static SB3 make_B3_10(void) {
    SB3 v;
    v.f0 = false;
    v.f1 = true;
    v.f2 = false;
    return v;
}

static SB3 make_B3_11(void) {
    SB3 v;
    v.f0 = true;
    v.f1 = false;
    v.f2 = true;
    return v;
}

static bool same_B3(SB3 a, SB3 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2; }

SB3 hkl_named_B3(SB3 a, int32_t k);

SB3 c_echo_B3(SB3 a, int32_t k) {
    CHECK(same_B3(a, make_B3_1()) && k == 2, "echo B3 argument");
    return make_B3_2();
}

SB3 c_many1_B3(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SB3 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SB3 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 B3 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 B3 fractions");
    CHECK(same_B3(x, make_B3_3()), "many1 B3 x");
    CHECK(same_B3(y, make_B3_4()), "many1 B3 y");
    return make_B3_5();
}

SB3 c_many2_B3(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SB3 x, SB3 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 B3 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 B3 fractions");
    CHECK(same_B3(x, make_B3_6()), "many2 B3 x");
    CHECK(same_B3(y, make_B3_7()), "many2 B3 y");
    return make_B3_8();
}

int32_t c_call_B3(SB3 (*f)(SB3, int32_t)) {
    SB3 r = f(make_B3_9(), 3);
    CHECK(same_B3(r, make_B3_10()), "call B3 result");
    return 1;
}

int32_t c_call_many_B3(SB3 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SB3, double, double, double, double, double, double, double, SB3, int32_t)) {
    SB3 r = f(31, 32, 33, 34, 35, make_B3_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_B3_4(), 36);
    CHECK(same_B3(r, make_B3_11()), "call many B3 result");
    return 1;
}

SB3 (*c_get_echo_B3(void))(SB3, int32_t) { return c_echo_B3; }

int32_t c_named_B3(void) {
    SB3 r = hkl_named_B3(make_B3_9(), 3);
    CHECK(same_B3(r, make_B3_10()), "named B3 result");
    return 1;
}

static SEI32 make_EI32_1(void) {
    SEI32 v;
    v.f0 = 2;
    v.f1 = (int32_t)(151);
    return v;
}

static SEI32 make_EI32_2(void) {
    SEI32 v;
    v.f0 = 7;
    v.f1 = (int32_t)(-282);
    return v;
}

static SEI32 make_EI32_3(void) {
    SEI32 v;
    v.f0 = 1;
    v.f1 = (int32_t)(413);
    return v;
}

static SEI32 make_EI32_4(void) {
    SEI32 v;
    v.f0 = 2;
    v.f1 = (int32_t)(544);
    return v;
}

static SEI32 make_EI32_5(void) {
    SEI32 v;
    v.f0 = 7;
    v.f1 = (int32_t)(-675);
    return v;
}

static SEI32 make_EI32_6(void) {
    SEI32 v;
    v.f0 = 1;
    v.f1 = (int32_t)(806);
    return v;
}

static SEI32 make_EI32_7(void) {
    SEI32 v;
    v.f0 = 2;
    v.f1 = (int32_t)(937);
    return v;
}

static SEI32 make_EI32_8(void) {
    SEI32 v;
    v.f0 = 7;
    v.f1 = (int32_t)(-1068);
    return v;
}

static SEI32 make_EI32_9(void) {
    SEI32 v;
    v.f0 = 1;
    v.f1 = (int32_t)(1199);
    return v;
}

static SEI32 make_EI32_10(void) {
    SEI32 v;
    v.f0 = 2;
    v.f1 = (int32_t)(1330);
    return v;
}

static SEI32 make_EI32_11(void) {
    SEI32 v;
    v.f0 = 7;
    v.f1 = (int32_t)(-1461);
    return v;
}

static bool same_EI32(SEI32 a, SEI32 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SEI32 hkl_named_EI32(SEI32 a, int32_t k);

SEI32 c_echo_EI32(SEI32 a, int32_t k) {
    CHECK(same_EI32(a, make_EI32_1()) && k == 2, "echo EI32 argument");
    return make_EI32_2();
}

SEI32 c_many1_EI32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SEI32 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SEI32 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 EI32 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 EI32 fractions");
    CHECK(same_EI32(x, make_EI32_3()), "many1 EI32 x");
    CHECK(same_EI32(y, make_EI32_4()), "many1 EI32 y");
    return make_EI32_5();
}

SEI32 c_many2_EI32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SEI32 x, SEI32 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 EI32 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 EI32 fractions");
    CHECK(same_EI32(x, make_EI32_6()), "many2 EI32 x");
    CHECK(same_EI32(y, make_EI32_7()), "many2 EI32 y");
    return make_EI32_8();
}

int32_t c_call_EI32(SEI32 (*f)(SEI32, int32_t)) {
    SEI32 r = f(make_EI32_9(), 3);
    CHECK(same_EI32(r, make_EI32_10()), "call EI32 result");
    return 1;
}

int32_t c_call_many_EI32(SEI32 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SEI32, double, double, double, double, double, double, double, SEI32, int32_t)) {
    SEI32 r = f(31, 32, 33, 34, 35, make_EI32_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_EI32_4(), 36);
    CHECK(same_EI32(r, make_EI32_11()), "call many EI32 result");
    return 1;
}

SEI32 (*c_get_echo_EI32(void))(SEI32, int32_t) { return c_echo_EI32; }

int32_t c_named_EI32(void) {
    SEI32 r = hkl_named_EI32(make_EI32_9(), 3);
    CHECK(same_EI32(r, make_EI32_10()), "named EI32 result");
    return 1;
}

static SColor make_Color_1(void) {
    SColor v;
    v.f0 = (uint8_t)166ULL;
    v.f1 = (uint8_t)103ULL;
    v.f2 = (uint8_t)40ULL;
    v.f3 = (uint8_t)233ULL;
    return v;
}

static SColor make_Color_2(void) {
    SColor v;
    v.f0 = (uint8_t)57ULL;
    v.f1 = (uint8_t)250ULL;
    v.f2 = (uint8_t)187ULL;
    v.f3 = (uint8_t)124ULL;
    return v;
}

static SColor make_Color_3(void) {
    SColor v;
    v.f0 = (uint8_t)204ULL;
    v.f1 = (uint8_t)141ULL;
    v.f2 = (uint8_t)78ULL;
    v.f3 = (uint8_t)15ULL;
    return v;
}

static SColor make_Color_4(void) {
    SColor v;
    v.f0 = (uint8_t)95ULL;
    v.f1 = (uint8_t)32ULL;
    v.f2 = (uint8_t)225ULL;
    v.f3 = (uint8_t)162ULL;
    return v;
}

static SColor make_Color_5(void) {
    SColor v;
    v.f0 = (uint8_t)242ULL;
    v.f1 = (uint8_t)179ULL;
    v.f2 = (uint8_t)116ULL;
    v.f3 = (uint8_t)53ULL;
    return v;
}

static SColor make_Color_6(void) {
    SColor v;
    v.f0 = (uint8_t)133ULL;
    v.f1 = (uint8_t)70ULL;
    v.f2 = (uint8_t)7ULL;
    v.f3 = (uint8_t)200ULL;
    return v;
}

static SColor make_Color_7(void) {
    SColor v;
    v.f0 = (uint8_t)24ULL;
    v.f1 = (uint8_t)217ULL;
    v.f2 = (uint8_t)154ULL;
    v.f3 = (uint8_t)91ULL;
    return v;
}

static SColor make_Color_8(void) {
    SColor v;
    v.f0 = (uint8_t)171ULL;
    v.f1 = (uint8_t)108ULL;
    v.f2 = (uint8_t)45ULL;
    v.f3 = (uint8_t)238ULL;
    return v;
}

static SColor make_Color_9(void) {
    SColor v;
    v.f0 = (uint8_t)62ULL;
    v.f1 = (uint8_t)255ULL;
    v.f2 = (uint8_t)192ULL;
    v.f3 = (uint8_t)129ULL;
    return v;
}

static SColor make_Color_10(void) {
    SColor v;
    v.f0 = (uint8_t)209ULL;
    v.f1 = (uint8_t)146ULL;
    v.f2 = (uint8_t)83ULL;
    v.f3 = (uint8_t)20ULL;
    return v;
}

static SColor make_Color_11(void) {
    SColor v;
    v.f0 = (uint8_t)100ULL;
    v.f1 = (uint8_t)37ULL;
    v.f2 = (uint8_t)230ULL;
    v.f3 = (uint8_t)167ULL;
    return v;
}

static bool same_Color(SColor a, SColor b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3; }

SColor hkl_named_Color(SColor a, int32_t k);

SColor c_echo_Color(SColor a, int32_t k) {
    CHECK(same_Color(a, make_Color_1()) && k == 2, "echo Color argument");
    return make_Color_2();
}

SColor c_many1_Color(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SColor x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SColor y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 Color numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 Color fractions");
    CHECK(same_Color(x, make_Color_3()), "many1 Color x");
    CHECK(same_Color(y, make_Color_4()), "many1 Color y");
    return make_Color_5();
}

SColor c_many2_Color(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SColor x, SColor y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 Color numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 Color fractions");
    CHECK(same_Color(x, make_Color_6()), "many2 Color x");
    CHECK(same_Color(y, make_Color_7()), "many2 Color y");
    return make_Color_8();
}

int32_t c_call_Color(SColor (*f)(SColor, int32_t)) {
    SColor r = f(make_Color_9(), 3);
    CHECK(same_Color(r, make_Color_10()), "call Color result");
    return 1;
}

int32_t c_call_many_Color(SColor (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SColor, double, double, double, double, double, double, double, SColor, int32_t)) {
    SColor r = f(31, 32, 33, 34, 35, make_Color_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_Color_4(), 36);
    CHECK(same_Color(r, make_Color_11()), "call many Color result");
    return 1;
}

SColor (*c_get_echo_Color(void))(SColor, int32_t) { return c_echo_Color; }

int32_t c_named_Color(void) {
    SColor r = hkl_named_Color(make_Color_9(), 3);
    CHECK(same_Color(r, make_Color_10()), "named Color result");
    return 1;
}

static SMatrix make_Matrix_1(void) {
    SMatrix v;
    v.f0 = 34.0f;
    v.f1 = -962.25f;
    v.f2 = 42.5f;
    v.f3 = -953.75f;
    v.f4 = 51.0f;
    v.f5 = -945.25f;
    v.f6 = 59.5f;
    v.f7 = -936.75f;
    v.f8 = 68.0f;
    v.f9 = -928.25f;
    v.f10 = 76.5f;
    v.f11 = -919.75f;
    v.f12 = 85.0f;
    v.f13 = -911.25f;
    v.f14 = 93.5f;
    v.f15 = -902.75f;
    return v;
}

static SMatrix make_Matrix_2(void) {
    SMatrix v;
    v.f0 = -933.75f;
    v.f1 = 71.0f;
    v.f2 = -925.25f;
    v.f3 = 79.5f;
    v.f4 = -916.75f;
    v.f5 = 88.0f;
    v.f6 = -908.25f;
    v.f7 = 96.5f;
    v.f8 = -899.75f;
    v.f9 = 105.0f;
    v.f10 = -891.25f;
    v.f11 = 113.5f;
    v.f12 = -882.75f;
    v.f13 = 122.0f;
    v.f14 = -874.25f;
    v.f15 = 130.5f;
    return v;
}

static SMatrix make_Matrix_3(void) {
    SMatrix v;
    v.f0 = 99.5f;
    v.f1 = -896.75f;
    v.f2 = 108.0f;
    v.f3 = -888.25f;
    v.f4 = 116.5f;
    v.f5 = -879.75f;
    v.f6 = 125.0f;
    v.f7 = -871.25f;
    v.f8 = 133.5f;
    v.f9 = -862.75f;
    v.f10 = 142.0f;
    v.f11 = -854.25f;
    v.f12 = 150.5f;
    v.f13 = -845.75f;
    v.f14 = 159.0f;
    v.f15 = -837.25f;
    return v;
}

static SMatrix make_Matrix_4(void) {
    SMatrix v;
    v.f0 = -868.25f;
    v.f1 = 136.5f;
    v.f2 = -859.75f;
    v.f3 = 145.0f;
    v.f4 = -851.25f;
    v.f5 = 153.5f;
    v.f6 = -842.75f;
    v.f7 = 162.0f;
    v.f8 = -834.25f;
    v.f9 = 170.5f;
    v.f10 = -825.75f;
    v.f11 = 179.0f;
    v.f12 = -817.25f;
    v.f13 = 187.5f;
    v.f14 = -808.75f;
    v.f15 = 196.0f;
    return v;
}

static SMatrix make_Matrix_5(void) {
    SMatrix v;
    v.f0 = 165.0f;
    v.f1 = -831.25f;
    v.f2 = 173.5f;
    v.f3 = -822.75f;
    v.f4 = 182.0f;
    v.f5 = -814.25f;
    v.f6 = 190.5f;
    v.f7 = -805.75f;
    v.f8 = 199.0f;
    v.f9 = -797.25f;
    v.f10 = 207.5f;
    v.f11 = -788.75f;
    v.f12 = 216.0f;
    v.f13 = -780.25f;
    v.f14 = 224.5f;
    v.f15 = -771.75f;
    return v;
}

static SMatrix make_Matrix_6(void) {
    SMatrix v;
    v.f0 = -802.75f;
    v.f1 = 202.0f;
    v.f2 = -794.25f;
    v.f3 = 210.5f;
    v.f4 = -785.75f;
    v.f5 = 219.0f;
    v.f6 = -777.25f;
    v.f7 = 227.5f;
    v.f8 = -768.75f;
    v.f9 = 236.0f;
    v.f10 = -760.25f;
    v.f11 = 244.5f;
    v.f12 = -751.75f;
    v.f13 = 253.0f;
    v.f14 = -743.25f;
    v.f15 = 261.5f;
    return v;
}

static SMatrix make_Matrix_7(void) {
    SMatrix v;
    v.f0 = 230.5f;
    v.f1 = -765.75f;
    v.f2 = 239.0f;
    v.f3 = -757.25f;
    v.f4 = 247.5f;
    v.f5 = -748.75f;
    v.f6 = 256.0f;
    v.f7 = -740.25f;
    v.f8 = 264.5f;
    v.f9 = -731.75f;
    v.f10 = 273.0f;
    v.f11 = -723.25f;
    v.f12 = 281.5f;
    v.f13 = -714.75f;
    v.f14 = 290.0f;
    v.f15 = -706.25f;
    return v;
}

static SMatrix make_Matrix_8(void) {
    SMatrix v;
    v.f0 = -737.25f;
    v.f1 = 267.5f;
    v.f2 = -728.75f;
    v.f3 = 276.0f;
    v.f4 = -720.25f;
    v.f5 = 284.5f;
    v.f6 = -711.75f;
    v.f7 = 293.0f;
    v.f8 = -703.25f;
    v.f9 = 301.5f;
    v.f10 = -694.75f;
    v.f11 = 310.0f;
    v.f12 = -686.25f;
    v.f13 = 318.5f;
    v.f14 = -677.75f;
    v.f15 = 327.0f;
    return v;
}

static SMatrix make_Matrix_9(void) {
    SMatrix v;
    v.f0 = 296.0f;
    v.f1 = -700.25f;
    v.f2 = 304.5f;
    v.f3 = -691.75f;
    v.f4 = 313.0f;
    v.f5 = -683.25f;
    v.f6 = 321.5f;
    v.f7 = -674.75f;
    v.f8 = 330.0f;
    v.f9 = -666.25f;
    v.f10 = 338.5f;
    v.f11 = -657.75f;
    v.f12 = 347.0f;
    v.f13 = -649.25f;
    v.f14 = 355.5f;
    v.f15 = -640.75f;
    return v;
}

static SMatrix make_Matrix_10(void) {
    SMatrix v;
    v.f0 = -671.75f;
    v.f1 = 333.0f;
    v.f2 = -663.25f;
    v.f3 = 341.5f;
    v.f4 = -654.75f;
    v.f5 = 350.0f;
    v.f6 = -646.25f;
    v.f7 = 358.5f;
    v.f8 = -637.75f;
    v.f9 = 367.0f;
    v.f10 = -629.25f;
    v.f11 = 375.5f;
    v.f12 = -620.75f;
    v.f13 = 384.0f;
    v.f14 = -612.25f;
    v.f15 = 392.5f;
    return v;
}

static SMatrix make_Matrix_11(void) {
    SMatrix v;
    v.f0 = 361.5f;
    v.f1 = -634.75f;
    v.f2 = 370.0f;
    v.f3 = -626.25f;
    v.f4 = 378.5f;
    v.f5 = -617.75f;
    v.f6 = 387.0f;
    v.f7 = -609.25f;
    v.f8 = 395.5f;
    v.f9 = -600.75f;
    v.f10 = 404.0f;
    v.f11 = -592.25f;
    v.f12 = 412.5f;
    v.f13 = -583.75f;
    v.f14 = 421.0f;
    v.f15 = -575.25f;
    return v;
}

static bool same_Matrix(SMatrix a, SMatrix b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3 && a.f4 == b.f4 && a.f5 == b.f5 && a.f6 == b.f6 && a.f7 == b.f7 && a.f8 == b.f8 && a.f9 == b.f9 && a.f10 == b.f10 && a.f11 == b.f11 && a.f12 == b.f12 && a.f13 == b.f13 && a.f14 == b.f14 && a.f15 == b.f15; }

SMatrix hkl_named_Matrix(SMatrix a, int32_t k);

SMatrix c_echo_Matrix(SMatrix a, int32_t k) {
    CHECK(same_Matrix(a, make_Matrix_1()) && k == 2, "echo Matrix argument");
    return make_Matrix_2();
}

SMatrix c_many1_Matrix(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SMatrix x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SMatrix y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 Matrix numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 Matrix fractions");
    CHECK(same_Matrix(x, make_Matrix_3()), "many1 Matrix x");
    CHECK(same_Matrix(y, make_Matrix_4()), "many1 Matrix y");
    return make_Matrix_5();
}

SMatrix c_many2_Matrix(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SMatrix x, SMatrix y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 Matrix numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 Matrix fractions");
    CHECK(same_Matrix(x, make_Matrix_6()), "many2 Matrix x");
    CHECK(same_Matrix(y, make_Matrix_7()), "many2 Matrix y");
    return make_Matrix_8();
}

int32_t c_call_Matrix(SMatrix (*f)(SMatrix, int32_t)) {
    SMatrix r = f(make_Matrix_9(), 3);
    CHECK(same_Matrix(r, make_Matrix_10()), "call Matrix result");
    return 1;
}

int32_t c_call_many_Matrix(SMatrix (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SMatrix, double, double, double, double, double, double, double, SMatrix, int32_t)) {
    SMatrix r = f(31, 32, 33, 34, 35, make_Matrix_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_Matrix_4(), 36);
    CHECK(same_Matrix(r, make_Matrix_11()), "call many Matrix result");
    return 1;
}

SMatrix (*c_get_echo_Matrix(void))(SMatrix, int32_t) { return c_echo_Matrix; }

int32_t c_named_Matrix(void) {
    SMatrix r = hkl_named_Matrix(make_Matrix_9(), 3);
    CHECK(same_Matrix(r, make_Matrix_10()), "named Matrix result");
    return 1;
}

static STexture make_Texture_1(void) {
    STexture v;
    v.f0 = (uint32_t)3507073702ULL;
    v.f1 = (int32_t)(151);
    v.f2 = (int32_t)(-168);
    v.f3 = (int32_t)(185);
    v.f4 = (int32_t)(202);
    return v;
}

static STexture make_Texture_2(void) {
    STexture v;
    v.f0 = (uint32_t)3345807417ULL;
    v.f1 = (int32_t)(-282);
    v.f2 = (int32_t)(299);
    v.f3 = (int32_t)(316);
    v.f4 = (int32_t)(-333);
    return v;
}

static STexture make_Texture_3(void) {
    STexture v;
    v.f0 = (uint32_t)3184541132ULL;
    v.f1 = (int32_t)(413);
    v.f2 = (int32_t)(430);
    v.f3 = (int32_t)(-447);
    v.f4 = (int32_t)(464);
    return v;
}

static STexture make_Texture_4(void) {
    STexture v;
    v.f0 = (uint32_t)3023274847ULL;
    v.f1 = (int32_t)(544);
    v.f2 = (int32_t)(-561);
    v.f3 = (int32_t)(578);
    v.f4 = (int32_t)(595);
    return v;
}

static STexture make_Texture_5(void) {
    STexture v;
    v.f0 = (uint32_t)2862008562ULL;
    v.f1 = (int32_t)(-675);
    v.f2 = (int32_t)(692);
    v.f3 = (int32_t)(709);
    v.f4 = (int32_t)(-726);
    return v;
}

static STexture make_Texture_6(void) {
    STexture v;
    v.f0 = (uint32_t)2700742277ULL;
    v.f1 = (int32_t)(806);
    v.f2 = (int32_t)(823);
    v.f3 = (int32_t)(-840);
    v.f4 = (int32_t)(857);
    return v;
}

static STexture make_Texture_7(void) {
    STexture v;
    v.f0 = (uint32_t)2539475992ULL;
    v.f1 = (int32_t)(937);
    v.f2 = (int32_t)(-954);
    v.f3 = (int32_t)(971);
    v.f4 = (int32_t)(988);
    return v;
}

static STexture make_Texture_8(void) {
    STexture v;
    v.f0 = (uint32_t)2378209707ULL;
    v.f1 = (int32_t)(-1068);
    v.f2 = (int32_t)(1085);
    v.f3 = (int32_t)(1102);
    v.f4 = (int32_t)(-1119);
    return v;
}

static STexture make_Texture_9(void) {
    STexture v;
    v.f0 = (uint32_t)2216943422ULL;
    v.f1 = (int32_t)(1199);
    v.f2 = (int32_t)(1216);
    v.f3 = (int32_t)(-1233);
    v.f4 = (int32_t)(1250);
    return v;
}

static STexture make_Texture_10(void) {
    STexture v;
    v.f0 = (uint32_t)2055677137ULL;
    v.f1 = (int32_t)(1330);
    v.f2 = (int32_t)(-1347);
    v.f3 = (int32_t)(1364);
    v.f4 = (int32_t)(1381);
    return v;
}

static STexture make_Texture_11(void) {
    STexture v;
    v.f0 = (uint32_t)1894410852ULL;
    v.f1 = (int32_t)(-1461);
    v.f2 = (int32_t)(1478);
    v.f3 = (int32_t)(1495);
    v.f4 = (int32_t)(-1512);
    return v;
}

static bool same_Texture(STexture a, STexture b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3 && a.f4 == b.f4; }

STexture hkl_named_Texture(STexture a, int32_t k);

STexture c_echo_Texture(STexture a, int32_t k) {
    CHECK(same_Texture(a, make_Texture_1()) && k == 2, "echo Texture argument");
    return make_Texture_2();
}

STexture c_many1_Texture(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, STexture x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, STexture y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 Texture numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 Texture fractions");
    CHECK(same_Texture(x, make_Texture_3()), "many1 Texture x");
    CHECK(same_Texture(y, make_Texture_4()), "many1 Texture y");
    return make_Texture_5();
}

STexture c_many2_Texture(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, STexture x, STexture y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 Texture numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 Texture fractions");
    CHECK(same_Texture(x, make_Texture_6()), "many2 Texture x");
    CHECK(same_Texture(y, make_Texture_7()), "many2 Texture y");
    return make_Texture_8();
}

int32_t c_call_Texture(STexture (*f)(STexture, int32_t)) {
    STexture r = f(make_Texture_9(), 3);
    CHECK(same_Texture(r, make_Texture_10()), "call Texture result");
    return 1;
}

int32_t c_call_many_Texture(STexture (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, STexture, double, double, double, double, double, double, double, STexture, int32_t)) {
    STexture r = f(31, 32, 33, 34, 35, make_Texture_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_Texture_4(), 36);
    CHECK(same_Texture(r, make_Texture_11()), "call many Texture result");
    return 1;
}

STexture (*c_get_echo_Texture(void))(STexture, int32_t) { return c_echo_Texture; }

int32_t c_named_Texture(void) {
    STexture r = hkl_named_Texture(make_Texture_9(), 3);
    CHECK(same_Texture(r, make_Texture_10()), "named Texture result");
    return 1;
}

static SCamera3D make_Camera3D_1(void) {
    SCamera3D v;
    v.f0.f0 = 34.0f;
    v.f0.f1 = -962.25f;
    v.f0.f2 = 42.5f;
    v.f1.f0 = -953.75f;
    v.f1.f1 = 51.0f;
    v.f1.f2 = -945.25f;
    v.f2.f0 = 59.5f;
    v.f2.f1 = -936.75f;
    v.f2.f2 = 68.0f;
    v.f3 = -928.25f;
    v.f4 = (int32_t)(304);
    return v;
}

static SCamera3D make_Camera3D_2(void) {
    SCamera3D v;
    v.f0.f0 = -933.75f;
    v.f0.f1 = 71.0f;
    v.f0.f2 = -925.25f;
    v.f1.f0 = 79.5f;
    v.f1.f1 = -916.75f;
    v.f1.f2 = 88.0f;
    v.f2.f0 = -908.25f;
    v.f2.f1 = 96.5f;
    v.f2.f2 = -899.75f;
    v.f3 = 105.0f;
    v.f4 = (int32_t)(-435);
    return v;
}

static SCamera3D make_Camera3D_3(void) {
    SCamera3D v;
    v.f0.f0 = 99.5f;
    v.f0.f1 = -896.75f;
    v.f0.f2 = 108.0f;
    v.f1.f0 = -888.25f;
    v.f1.f1 = 116.5f;
    v.f1.f2 = -879.75f;
    v.f2.f0 = 125.0f;
    v.f2.f1 = -871.25f;
    v.f2.f2 = 133.5f;
    v.f3 = -862.75f;
    v.f4 = (int32_t)(566);
    return v;
}

static SCamera3D make_Camera3D_4(void) {
    SCamera3D v;
    v.f0.f0 = -868.25f;
    v.f0.f1 = 136.5f;
    v.f0.f2 = -859.75f;
    v.f1.f0 = 145.0f;
    v.f1.f1 = -851.25f;
    v.f1.f2 = 153.5f;
    v.f2.f0 = -842.75f;
    v.f2.f1 = 162.0f;
    v.f2.f2 = -834.25f;
    v.f3 = 170.5f;
    v.f4 = (int32_t)(697);
    return v;
}

static SCamera3D make_Camera3D_5(void) {
    SCamera3D v;
    v.f0.f0 = 165.0f;
    v.f0.f1 = -831.25f;
    v.f0.f2 = 173.5f;
    v.f1.f0 = -822.75f;
    v.f1.f1 = 182.0f;
    v.f1.f2 = -814.25f;
    v.f2.f0 = 190.5f;
    v.f2.f1 = -805.75f;
    v.f2.f2 = 199.0f;
    v.f3 = -797.25f;
    v.f4 = (int32_t)(-828);
    return v;
}

static SCamera3D make_Camera3D_6(void) {
    SCamera3D v;
    v.f0.f0 = -802.75f;
    v.f0.f1 = 202.0f;
    v.f0.f2 = -794.25f;
    v.f1.f0 = 210.5f;
    v.f1.f1 = -785.75f;
    v.f1.f2 = 219.0f;
    v.f2.f0 = -777.25f;
    v.f2.f1 = 227.5f;
    v.f2.f2 = -768.75f;
    v.f3 = 236.0f;
    v.f4 = (int32_t)(959);
    return v;
}

static SCamera3D make_Camera3D_7(void) {
    SCamera3D v;
    v.f0.f0 = 230.5f;
    v.f0.f1 = -765.75f;
    v.f0.f2 = 239.0f;
    v.f1.f0 = -757.25f;
    v.f1.f1 = 247.5f;
    v.f1.f2 = -748.75f;
    v.f2.f0 = 256.0f;
    v.f2.f1 = -740.25f;
    v.f2.f2 = 264.5f;
    v.f3 = -731.75f;
    v.f4 = (int32_t)(1090);
    return v;
}

static SCamera3D make_Camera3D_8(void) {
    SCamera3D v;
    v.f0.f0 = -737.25f;
    v.f0.f1 = 267.5f;
    v.f0.f2 = -728.75f;
    v.f1.f0 = 276.0f;
    v.f1.f1 = -720.25f;
    v.f1.f2 = 284.5f;
    v.f2.f0 = -711.75f;
    v.f2.f1 = 293.0f;
    v.f2.f2 = -703.25f;
    v.f3 = 301.5f;
    v.f4 = (int32_t)(-1221);
    return v;
}

static SCamera3D make_Camera3D_9(void) {
    SCamera3D v;
    v.f0.f0 = 296.0f;
    v.f0.f1 = -700.25f;
    v.f0.f2 = 304.5f;
    v.f1.f0 = -691.75f;
    v.f1.f1 = 313.0f;
    v.f1.f2 = -683.25f;
    v.f2.f0 = 321.5f;
    v.f2.f1 = -674.75f;
    v.f2.f2 = 330.0f;
    v.f3 = -666.25f;
    v.f4 = (int32_t)(1352);
    return v;
}

static SCamera3D make_Camera3D_10(void) {
    SCamera3D v;
    v.f0.f0 = -671.75f;
    v.f0.f1 = 333.0f;
    v.f0.f2 = -663.25f;
    v.f1.f0 = 341.5f;
    v.f1.f1 = -654.75f;
    v.f1.f2 = 350.0f;
    v.f2.f0 = -646.25f;
    v.f2.f1 = 358.5f;
    v.f2.f2 = -637.75f;
    v.f3 = 367.0f;
    v.f4 = (int32_t)(1483);
    return v;
}

static SCamera3D make_Camera3D_11(void) {
    SCamera3D v;
    v.f0.f0 = 361.5f;
    v.f0.f1 = -634.75f;
    v.f0.f2 = 370.0f;
    v.f1.f0 = -626.25f;
    v.f1.f1 = 378.5f;
    v.f1.f2 = -617.75f;
    v.f2.f0 = 387.0f;
    v.f2.f1 = -609.25f;
    v.f2.f2 = 395.5f;
    v.f3 = -600.75f;
    v.f4 = (int32_t)(-1614);
    return v;
}

static bool same_Camera3D(SCamera3D a, SCamera3D b) { return a.f0.f0 == b.f0.f0 && a.f0.f1 == b.f0.f1 && a.f0.f2 == b.f0.f2 && a.f1.f0 == b.f1.f0 && a.f1.f1 == b.f1.f1 && a.f1.f2 == b.f1.f2 && a.f2.f0 == b.f2.f0 && a.f2.f1 == b.f2.f1 && a.f2.f2 == b.f2.f2 && a.f3 == b.f3 && a.f4 == b.f4; }

SCamera3D hkl_named_Camera3D(SCamera3D a, int32_t k);

SCamera3D c_echo_Camera3D(SCamera3D a, int32_t k) {
    CHECK(same_Camera3D(a, make_Camera3D_1()) && k == 2, "echo Camera3D argument");
    return make_Camera3D_2();
}

SCamera3D c_many1_Camera3D(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SCamera3D x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SCamera3D y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 Camera3D numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 Camera3D fractions");
    CHECK(same_Camera3D(x, make_Camera3D_3()), "many1 Camera3D x");
    CHECK(same_Camera3D(y, make_Camera3D_4()), "many1 Camera3D y");
    return make_Camera3D_5();
}

SCamera3D c_many2_Camera3D(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SCamera3D x, SCamera3D y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 Camera3D numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 Camera3D fractions");
    CHECK(same_Camera3D(x, make_Camera3D_6()), "many2 Camera3D x");
    CHECK(same_Camera3D(y, make_Camera3D_7()), "many2 Camera3D y");
    return make_Camera3D_8();
}

int32_t c_call_Camera3D(SCamera3D (*f)(SCamera3D, int32_t)) {
    SCamera3D r = f(make_Camera3D_9(), 3);
    CHECK(same_Camera3D(r, make_Camera3D_10()), "call Camera3D result");
    return 1;
}

int32_t c_call_many_Camera3D(SCamera3D (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SCamera3D, double, double, double, double, double, double, double, SCamera3D, int32_t)) {
    SCamera3D r = f(31, 32, 33, 34, 35, make_Camera3D_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_Camera3D_4(), 36);
    CHECK(same_Camera3D(r, make_Camera3D_11()), "call many Camera3D result");
    return 1;
}

SCamera3D (*c_get_echo_Camera3D(void))(SCamera3D, int32_t) { return c_echo_Camera3D; }

int32_t c_named_Camera3D(void) {
    SCamera3D r = hkl_named_Camera3D(make_Camera3D_9(), 3);
    CHECK(same_Camera3D(r, make_Camera3D_10()), "named Camera3D result");
    return 1;
}

static SP1I8I32 make_P1I8I32_1(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(6);
    v.f1 = (int32_t)(151);
    return v;
}

static SP1I8I32 make_P1I8I32_2(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(9);
    v.f1 = (int32_t)(-282);
    return v;
}

static SP1I8I32 make_P1I8I32_3(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(-12);
    v.f1 = (int32_t)(413);
    return v;
}

static SP1I8I32 make_P1I8I32_4(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(15);
    v.f1 = (int32_t)(544);
    return v;
}

static SP1I8I32 make_P1I8I32_5(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(18);
    v.f1 = (int32_t)(-675);
    return v;
}

static SP1I8I32 make_P1I8I32_6(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(-21);
    v.f1 = (int32_t)(806);
    return v;
}

static SP1I8I32 make_P1I8I32_7(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(24);
    v.f1 = (int32_t)(937);
    return v;
}

static SP1I8I32 make_P1I8I32_8(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(27);
    v.f1 = (int32_t)(-1068);
    return v;
}

static SP1I8I32 make_P1I8I32_9(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(-30);
    v.f1 = (int32_t)(1199);
    return v;
}

static SP1I8I32 make_P1I8I32_10(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(33);
    v.f1 = (int32_t)(1330);
    return v;
}

static SP1I8I32 make_P1I8I32_11(void) {
    SP1I8I32 v;
    v.f0 = (int8_t)(36);
    v.f1 = (int32_t)(-1461);
    return v;
}

static bool same_P1I8I32(SP1I8I32 a, SP1I8I32 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SP1I8I32 hkl_named_P1I8I32(SP1I8I32 a, int32_t k);

SP1I8I32 c_echo_P1I8I32(SP1I8I32 a, int32_t k) {
    CHECK(same_P1I8I32(a, make_P1I8I32_1()) && k == 2, "echo P1I8I32 argument");
    return make_P1I8I32_2();
}

SP1I8I32 c_many1_P1I8I32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SP1I8I32 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SP1I8I32 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 P1I8I32 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 P1I8I32 fractions");
    CHECK(same_P1I8I32(x, make_P1I8I32_3()), "many1 P1I8I32 x");
    CHECK(same_P1I8I32(y, make_P1I8I32_4()), "many1 P1I8I32 y");
    return make_P1I8I32_5();
}

SP1I8I32 c_many2_P1I8I32(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SP1I8I32 x, SP1I8I32 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 P1I8I32 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 P1I8I32 fractions");
    CHECK(same_P1I8I32(x, make_P1I8I32_6()), "many2 P1I8I32 x");
    CHECK(same_P1I8I32(y, make_P1I8I32_7()), "many2 P1I8I32 y");
    return make_P1I8I32_8();
}

int32_t c_call_P1I8I32(SP1I8I32 (*f)(SP1I8I32, int32_t)) {
    SP1I8I32 r = f(make_P1I8I32_9(), 3);
    CHECK(same_P1I8I32(r, make_P1I8I32_10()), "call P1I8I32 result");
    return 1;
}

int32_t c_call_many_P1I8I32(SP1I8I32 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SP1I8I32, double, double, double, double, double, double, double, SP1I8I32, int32_t)) {
    SP1I8I32 r = f(31, 32, 33, 34, 35, make_P1I8I32_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_P1I8I32_4(), 36);
    CHECK(same_P1I8I32(r, make_P1I8I32_11()), "call many P1I8I32 result");
    return 1;
}

SP1I8I32 (*c_get_echo_P1I8I32(void))(SP1I8I32, int32_t) { return c_echo_P1I8I32; }

int32_t c_named_P1I8I32(void) {
    SP1I8I32 r = hkl_named_P1I8I32(make_P1I8I32_9(), 3);
    CHECK(same_P1I8I32(r, make_P1I8I32_10()), "named P1I8I32 result");
    return 1;
}

static SP1I8F32x2 make_P1I8F32x2_1(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(6);
    v.f1 = -962.25f;
    v.f2 = 42.5f;
    return v;
}

static SP1I8F32x2 make_P1I8F32x2_2(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(9);
    v.f1 = 71.0f;
    v.f2 = -925.25f;
    return v;
}

static SP1I8F32x2 make_P1I8F32x2_3(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(-12);
    v.f1 = -896.75f;
    v.f2 = 108.0f;
    return v;
}

static SP1I8F32x2 make_P1I8F32x2_4(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(15);
    v.f1 = 136.5f;
    v.f2 = -859.75f;
    return v;
}

static SP1I8F32x2 make_P1I8F32x2_5(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(18);
    v.f1 = -831.25f;
    v.f2 = 173.5f;
    return v;
}

static SP1I8F32x2 make_P1I8F32x2_6(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(-21);
    v.f1 = 202.0f;
    v.f2 = -794.25f;
    return v;
}

static SP1I8F32x2 make_P1I8F32x2_7(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(24);
    v.f1 = -765.75f;
    v.f2 = 239.0f;
    return v;
}

static SP1I8F32x2 make_P1I8F32x2_8(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(27);
    v.f1 = 267.5f;
    v.f2 = -728.75f;
    return v;
}

static SP1I8F32x2 make_P1I8F32x2_9(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(-30);
    v.f1 = -700.25f;
    v.f2 = 304.5f;
    return v;
}

static SP1I8F32x2 make_P1I8F32x2_10(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(33);
    v.f1 = 333.0f;
    v.f2 = -663.25f;
    return v;
}

static SP1I8F32x2 make_P1I8F32x2_11(void) {
    SP1I8F32x2 v;
    v.f0 = (int8_t)(36);
    v.f1 = -634.75f;
    v.f2 = 370.0f;
    return v;
}

static bool same_P1I8F32x2(SP1I8F32x2 a, SP1I8F32x2 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2; }

SP1I8F32x2 hkl_named_P1I8F32x2(SP1I8F32x2 a, int32_t k);

SP1I8F32x2 c_echo_P1I8F32x2(SP1I8F32x2 a, int32_t k) {
    CHECK(same_P1I8F32x2(a, make_P1I8F32x2_1()) && k == 2, "echo P1I8F32x2 argument");
    return make_P1I8F32x2_2();
}

SP1I8F32x2 c_many1_P1I8F32x2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SP1I8F32x2 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SP1I8F32x2 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 P1I8F32x2 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 P1I8F32x2 fractions");
    CHECK(same_P1I8F32x2(x, make_P1I8F32x2_3()), "many1 P1I8F32x2 x");
    CHECK(same_P1I8F32x2(y, make_P1I8F32x2_4()), "many1 P1I8F32x2 y");
    return make_P1I8F32x2_5();
}

SP1I8F32x2 c_many2_P1I8F32x2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SP1I8F32x2 x, SP1I8F32x2 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 P1I8F32x2 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 P1I8F32x2 fractions");
    CHECK(same_P1I8F32x2(x, make_P1I8F32x2_6()), "many2 P1I8F32x2 x");
    CHECK(same_P1I8F32x2(y, make_P1I8F32x2_7()), "many2 P1I8F32x2 y");
    return make_P1I8F32x2_8();
}

int32_t c_call_P1I8F32x2(SP1I8F32x2 (*f)(SP1I8F32x2, int32_t)) {
    SP1I8F32x2 r = f(make_P1I8F32x2_9(), 3);
    CHECK(same_P1I8F32x2(r, make_P1I8F32x2_10()), "call P1I8F32x2 result");
    return 1;
}

int32_t c_call_many_P1I8F32x2(SP1I8F32x2 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SP1I8F32x2, double, double, double, double, double, double, double, SP1I8F32x2, int32_t)) {
    SP1I8F32x2 r = f(31, 32, 33, 34, 35, make_P1I8F32x2_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_P1I8F32x2_4(), 36);
    CHECK(same_P1I8F32x2(r, make_P1I8F32x2_11()), "call many P1I8F32x2 result");
    return 1;
}

SP1I8F32x2 (*c_get_echo_P1I8F32x2(void))(SP1I8F32x2, int32_t) { return c_echo_P1I8F32x2; }

int32_t c_named_P1I8F32x2(void) {
    SP1I8F32x2 r = hkl_named_P1I8F32x2(make_P1I8F32x2_9(), 3);
    CHECK(same_P1I8F32x2(r, make_P1I8F32x2_10()), "named P1I8F32x2 result");
    return 1;
}

static SP2I8I32I16 make_P2I8I32I16_1(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(6);
    v.f1 = (int32_t)(151);
    v.f2 = (int16_t)(-168);
    return v;
}

static SP2I8I32I16 make_P2I8I32I16_2(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(9);
    v.f1 = (int32_t)(-282);
    v.f2 = (int16_t)(299);
    return v;
}

static SP2I8I32I16 make_P2I8I32I16_3(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(-12);
    v.f1 = (int32_t)(413);
    v.f2 = (int16_t)(430);
    return v;
}

static SP2I8I32I16 make_P2I8I32I16_4(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(15);
    v.f1 = (int32_t)(544);
    v.f2 = (int16_t)(-561);
    return v;
}

static SP2I8I32I16 make_P2I8I32I16_5(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(18);
    v.f1 = (int32_t)(-675);
    v.f2 = (int16_t)(692);
    return v;
}

static SP2I8I32I16 make_P2I8I32I16_6(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(-21);
    v.f1 = (int32_t)(806);
    v.f2 = (int16_t)(823);
    return v;
}

static SP2I8I32I16 make_P2I8I32I16_7(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(24);
    v.f1 = (int32_t)(937);
    v.f2 = (int16_t)(-954);
    return v;
}

static SP2I8I32I16 make_P2I8I32I16_8(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(27);
    v.f1 = (int32_t)(-1068);
    v.f2 = (int16_t)(1085);
    return v;
}

static SP2I8I32I16 make_P2I8I32I16_9(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(-30);
    v.f1 = (int32_t)(1199);
    v.f2 = (int16_t)(1216);
    return v;
}

static SP2I8I32I16 make_P2I8I32I16_10(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(33);
    v.f1 = (int32_t)(1330);
    v.f2 = (int16_t)(-1347);
    return v;
}

static SP2I8I32I16 make_P2I8I32I16_11(void) {
    SP2I8I32I16 v;
    v.f0 = (int8_t)(36);
    v.f1 = (int32_t)(-1461);
    v.f2 = (int16_t)(1478);
    return v;
}

static bool same_P2I8I32I16(SP2I8I32I16 a, SP2I8I32I16 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2; }

SP2I8I32I16 hkl_named_P2I8I32I16(SP2I8I32I16 a, int32_t k);

SP2I8I32I16 c_echo_P2I8I32I16(SP2I8I32I16 a, int32_t k) {
    CHECK(same_P2I8I32I16(a, make_P2I8I32I16_1()) && k == 2, "echo P2I8I32I16 argument");
    return make_P2I8I32I16_2();
}

SP2I8I32I16 c_many1_P2I8I32I16(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SP2I8I32I16 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SP2I8I32I16 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 P2I8I32I16 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 P2I8I32I16 fractions");
    CHECK(same_P2I8I32I16(x, make_P2I8I32I16_3()), "many1 P2I8I32I16 x");
    CHECK(same_P2I8I32I16(y, make_P2I8I32I16_4()), "many1 P2I8I32I16 y");
    return make_P2I8I32I16_5();
}

SP2I8I32I16 c_many2_P2I8I32I16(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SP2I8I32I16 x, SP2I8I32I16 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 P2I8I32I16 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 P2I8I32I16 fractions");
    CHECK(same_P2I8I32I16(x, make_P2I8I32I16_6()), "many2 P2I8I32I16 x");
    CHECK(same_P2I8I32I16(y, make_P2I8I32I16_7()), "many2 P2I8I32I16 y");
    return make_P2I8I32I16_8();
}

int32_t c_call_P2I8I32I16(SP2I8I32I16 (*f)(SP2I8I32I16, int32_t)) {
    SP2I8I32I16 r = f(make_P2I8I32I16_9(), 3);
    CHECK(same_P2I8I32I16(r, make_P2I8I32I16_10()), "call P2I8I32I16 result");
    return 1;
}

int32_t c_call_many_P2I8I32I16(SP2I8I32I16 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SP2I8I32I16, double, double, double, double, double, double, double, SP2I8I32I16, int32_t)) {
    SP2I8I32I16 r = f(31, 32, 33, 34, 35, make_P2I8I32I16_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_P2I8I32I16_4(), 36);
    CHECK(same_P2I8I32I16(r, make_P2I8I32I16_11()), "call many P2I8I32I16 result");
    return 1;
}

SP2I8I32I16 (*c_get_echo_P2I8I32I16(void))(SP2I8I32I16, int32_t) { return c_echo_P2I8I32I16; }

int32_t c_named_P2I8I32I16(void) {
    SP2I8I32I16 r = hkl_named_P2I8I32I16(make_P2I8I32I16_9(), 3);
    CHECK(same_P2I8I32I16(r, make_P2I8I32I16_10()), "named P2I8I32I16 result");
    return 1;
}

static SA16F32x2 make_A16F32x2_1(void) {
    SA16F32x2 v;
    v.f0 = 34.0f;
    v.f1 = -962.25f;
    return v;
}

static SA16F32x2 make_A16F32x2_2(void) {
    SA16F32x2 v;
    v.f0 = -933.75f;
    v.f1 = 71.0f;
    return v;
}

static SA16F32x2 make_A16F32x2_3(void) {
    SA16F32x2 v;
    v.f0 = 99.5f;
    v.f1 = -896.75f;
    return v;
}

static SA16F32x2 make_A16F32x2_4(void) {
    SA16F32x2 v;
    v.f0 = -868.25f;
    v.f1 = 136.5f;
    return v;
}

static SA16F32x2 make_A16F32x2_5(void) {
    SA16F32x2 v;
    v.f0 = 165.0f;
    v.f1 = -831.25f;
    return v;
}

static SA16F32x2 make_A16F32x2_6(void) {
    SA16F32x2 v;
    v.f0 = -802.75f;
    v.f1 = 202.0f;
    return v;
}

static SA16F32x2 make_A16F32x2_7(void) {
    SA16F32x2 v;
    v.f0 = 230.5f;
    v.f1 = -765.75f;
    return v;
}

static SA16F32x2 make_A16F32x2_8(void) {
    SA16F32x2 v;
    v.f0 = -737.25f;
    v.f1 = 267.5f;
    return v;
}

static SA16F32x2 make_A16F32x2_9(void) {
    SA16F32x2 v;
    v.f0 = 296.0f;
    v.f1 = -700.25f;
    return v;
}

static SA16F32x2 make_A16F32x2_10(void) {
    SA16F32x2 v;
    v.f0 = -671.75f;
    v.f1 = 333.0f;
    return v;
}

static SA16F32x2 make_A16F32x2_11(void) {
    SA16F32x2 v;
    v.f0 = 361.5f;
    v.f1 = -634.75f;
    return v;
}

static bool same_A16F32x2(SA16F32x2 a, SA16F32x2 b) { return a.f0 == b.f0 && a.f1 == b.f1; }

SA16F32x2 hkl_named_A16F32x2(SA16F32x2 a, int32_t k);

SA16F32x2 c_echo_A16F32x2(SA16F32x2 a, int32_t k) {
    CHECK(same_A16F32x2(a, make_A16F32x2_1()) && k == 2, "echo A16F32x2 argument");
    return make_A16F32x2_2();
}

SA16F32x2 c_many1_A16F32x2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SA16F32x2 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SA16F32x2 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 A16F32x2 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 A16F32x2 fractions");
    CHECK(same_A16F32x2(x, make_A16F32x2_3()), "many1 A16F32x2 x");
    CHECK(same_A16F32x2(y, make_A16F32x2_4()), "many1 A16F32x2 y");
    return make_A16F32x2_5();
}

SA16F32x2 c_many2_A16F32x2(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SA16F32x2 x, SA16F32x2 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 A16F32x2 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 A16F32x2 fractions");
    CHECK(same_A16F32x2(x, make_A16F32x2_6()), "many2 A16F32x2 x");
    CHECK(same_A16F32x2(y, make_A16F32x2_7()), "many2 A16F32x2 y");
    return make_A16F32x2_8();
}

int32_t c_call_A16F32x2(SA16F32x2 (*f)(SA16F32x2, int32_t)) {
    SA16F32x2 r = f(make_A16F32x2_9(), 3);
    CHECK(same_A16F32x2(r, make_A16F32x2_10()), "call A16F32x2 result");
    return 1;
}

int32_t c_call_many_A16F32x2(SA16F32x2 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SA16F32x2, double, double, double, double, double, double, double, SA16F32x2, int32_t)) {
    SA16F32x2 r = f(31, 32, 33, 34, 35, make_A16F32x2_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_A16F32x2_4(), 36);
    CHECK(same_A16F32x2(r, make_A16F32x2_11()), "call many A16F32x2 result");
    return 1;
}

SA16F32x2 (*c_get_echo_A16F32x2(void))(SA16F32x2, int32_t) { return c_echo_A16F32x2; }

int32_t c_named_A16F32x2(void) {
    SA16F32x2 r = hkl_named_A16F32x2(make_A16F32x2_9(), 3);
    CHECK(same_A16F32x2(r, make_A16F32x2_10()), "named A16F32x2 result");
    return 1;
}

static SA16F32x4 make_A16F32x4_1(void) {
    SA16F32x4 v;
    v.f0 = 34.0f;
    v.f1 = -962.25f;
    v.f2 = 42.5f;
    v.f3 = -953.75f;
    return v;
}

static SA16F32x4 make_A16F32x4_2(void) {
    SA16F32x4 v;
    v.f0 = -933.75f;
    v.f1 = 71.0f;
    v.f2 = -925.25f;
    v.f3 = 79.5f;
    return v;
}

static SA16F32x4 make_A16F32x4_3(void) {
    SA16F32x4 v;
    v.f0 = 99.5f;
    v.f1 = -896.75f;
    v.f2 = 108.0f;
    v.f3 = -888.25f;
    return v;
}

static SA16F32x4 make_A16F32x4_4(void) {
    SA16F32x4 v;
    v.f0 = -868.25f;
    v.f1 = 136.5f;
    v.f2 = -859.75f;
    v.f3 = 145.0f;
    return v;
}

static SA16F32x4 make_A16F32x4_5(void) {
    SA16F32x4 v;
    v.f0 = 165.0f;
    v.f1 = -831.25f;
    v.f2 = 173.5f;
    v.f3 = -822.75f;
    return v;
}

static SA16F32x4 make_A16F32x4_6(void) {
    SA16F32x4 v;
    v.f0 = -802.75f;
    v.f1 = 202.0f;
    v.f2 = -794.25f;
    v.f3 = 210.5f;
    return v;
}

static SA16F32x4 make_A16F32x4_7(void) {
    SA16F32x4 v;
    v.f0 = 230.5f;
    v.f1 = -765.75f;
    v.f2 = 239.0f;
    v.f3 = -757.25f;
    return v;
}

static SA16F32x4 make_A16F32x4_8(void) {
    SA16F32x4 v;
    v.f0 = -737.25f;
    v.f1 = 267.5f;
    v.f2 = -728.75f;
    v.f3 = 276.0f;
    return v;
}

static SA16F32x4 make_A16F32x4_9(void) {
    SA16F32x4 v;
    v.f0 = 296.0f;
    v.f1 = -700.25f;
    v.f2 = 304.5f;
    v.f3 = -691.75f;
    return v;
}

static SA16F32x4 make_A16F32x4_10(void) {
    SA16F32x4 v;
    v.f0 = -671.75f;
    v.f1 = 333.0f;
    v.f2 = -663.25f;
    v.f3 = 341.5f;
    return v;
}

static SA16F32x4 make_A16F32x4_11(void) {
    SA16F32x4 v;
    v.f0 = 361.5f;
    v.f1 = -634.75f;
    v.f2 = 370.0f;
    v.f3 = -626.25f;
    return v;
}

static bool same_A16F32x4(SA16F32x4 a, SA16F32x4 b) { return a.f0 == b.f0 && a.f1 == b.f1 && a.f2 == b.f2 && a.f3 == b.f3; }

SA16F32x4 hkl_named_A16F32x4(SA16F32x4 a, int32_t k);

SA16F32x4 c_echo_A16F32x4(SA16F32x4 a, int32_t k) {
    CHECK(same_A16F32x4(a, make_A16F32x4_1()) && k == 2, "echo A16F32x4 argument");
    return make_A16F32x4_2();
}

SA16F32x4 c_many1_A16F32x4(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SA16F32x4 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SA16F32x4 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 A16F32x4 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 A16F32x4 fractions");
    CHECK(same_A16F32x4(x, make_A16F32x4_3()), "many1 A16F32x4 x");
    CHECK(same_A16F32x4(y, make_A16F32x4_4()), "many1 A16F32x4 y");
    return make_A16F32x4_5();
}

SA16F32x4 c_many2_A16F32x4(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SA16F32x4 x, SA16F32x4 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 A16F32x4 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 A16F32x4 fractions");
    CHECK(same_A16F32x4(x, make_A16F32x4_6()), "many2 A16F32x4 x");
    CHECK(same_A16F32x4(y, make_A16F32x4_7()), "many2 A16F32x4 y");
    return make_A16F32x4_8();
}

int32_t c_call_A16F32x4(SA16F32x4 (*f)(SA16F32x4, int32_t)) {
    SA16F32x4 r = f(make_A16F32x4_9(), 3);
    CHECK(same_A16F32x4(r, make_A16F32x4_10()), "call A16F32x4 result");
    return 1;
}

int32_t c_call_many_A16F32x4(SA16F32x4 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SA16F32x4, double, double, double, double, double, double, double, SA16F32x4, int32_t)) {
    SA16F32x4 r = f(31, 32, 33, 34, 35, make_A16F32x4_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_A16F32x4_4(), 36);
    CHECK(same_A16F32x4(r, make_A16F32x4_11()), "call many A16F32x4 result");
    return 1;
}

SA16F32x4 (*c_get_echo_A16F32x4(void))(SA16F32x4, int32_t) { return c_echo_A16F32x4; }

int32_t c_named_A16F32x4(void) {
    SA16F32x4 r = hkl_named_A16F32x4(make_A16F32x4_9(), 3);
    CHECK(same_A16F32x4(r, make_A16F32x4_10()), "named A16F32x4 result");
    return 1;
}

static SHoldsA16 make_HoldsA16_1(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(6);
    v.f1.f0 = -962.25f;
    v.f1.f1 = 42.5f;
    return v;
}

static SHoldsA16 make_HoldsA16_2(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(9);
    v.f1.f0 = 71.0f;
    v.f1.f1 = -925.25f;
    return v;
}

static SHoldsA16 make_HoldsA16_3(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(-12);
    v.f1.f0 = -896.75f;
    v.f1.f1 = 108.0f;
    return v;
}

static SHoldsA16 make_HoldsA16_4(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(15);
    v.f1.f0 = 136.5f;
    v.f1.f1 = -859.75f;
    return v;
}

static SHoldsA16 make_HoldsA16_5(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(18);
    v.f1.f0 = -831.25f;
    v.f1.f1 = 173.5f;
    return v;
}

static SHoldsA16 make_HoldsA16_6(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(-21);
    v.f1.f0 = 202.0f;
    v.f1.f1 = -794.25f;
    return v;
}

static SHoldsA16 make_HoldsA16_7(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(24);
    v.f1.f0 = -765.75f;
    v.f1.f1 = 239.0f;
    return v;
}

static SHoldsA16 make_HoldsA16_8(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(27);
    v.f1.f0 = 267.5f;
    v.f1.f1 = -728.75f;
    return v;
}

static SHoldsA16 make_HoldsA16_9(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(-30);
    v.f1.f0 = -700.25f;
    v.f1.f1 = 304.5f;
    return v;
}

static SHoldsA16 make_HoldsA16_10(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(33);
    v.f1.f0 = 333.0f;
    v.f1.f1 = -663.25f;
    return v;
}

static SHoldsA16 make_HoldsA16_11(void) {
    SHoldsA16 v;
    v.f0 = (int8_t)(36);
    v.f1.f0 = -634.75f;
    v.f1.f1 = 370.0f;
    return v;
}

static bool same_HoldsA16(SHoldsA16 a, SHoldsA16 b) { return a.f0 == b.f0 && a.f1.f0 == b.f1.f0 && a.f1.f1 == b.f1.f1; }

SHoldsA16 hkl_named_HoldsA16(SHoldsA16 a, int32_t k);

SHoldsA16 c_echo_HoldsA16(SHoldsA16 a, int32_t k) {
    CHECK(same_HoldsA16(a, make_HoldsA16_1()) && k == 2, "echo HoldsA16 argument");
    return make_HoldsA16_2();
}

SHoldsA16 c_many1_HoldsA16(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, SHoldsA16 x, double d1, double d2, double d3, double d4, double d5, double d6, double d7, SHoldsA16 y, int32_t z) {
    CHECK(a1 == 11 && a2 == 12 && a3 == 13 && a4 == 14 && a5 == 15 && z == 16, "many1 HoldsA16 numbers");
    CHECK(d1 == 1.5 && d2 == 2.5 && d3 == 3.5 && d4 == 4.5 && d5 == 5.5 && d6 == 6.5 && d7 == 7.5, "many1 HoldsA16 fractions");
    CHECK(same_HoldsA16(x, make_HoldsA16_3()), "many1 HoldsA16 x");
    CHECK(same_HoldsA16(y, make_HoldsA16_4()), "many1 HoldsA16 y");
    return make_HoldsA16_5();
}

SHoldsA16 c_many2_HoldsA16(int64_t a1, int64_t a2, int64_t a3, int64_t a4, int64_t a5, int64_t a6, double d1, double d2, double d3, double d4, double d5, double d6, double d7, double d8, SHoldsA16 x, SHoldsA16 y) {
    CHECK(a1 == 21 && a2 == 22 && a3 == 23 && a4 == 24 && a5 == 25 && a6 == 26, "many2 HoldsA16 numbers");
    CHECK(d1 == 1.25 && d2 == 2.25 && d3 == 3.25 && d4 == 4.25 && d5 == 5.25 && d6 == 6.25 && d7 == 7.25 && d8 == 8.25, "many2 HoldsA16 fractions");
    CHECK(same_HoldsA16(x, make_HoldsA16_6()), "many2 HoldsA16 x");
    CHECK(same_HoldsA16(y, make_HoldsA16_7()), "many2 HoldsA16 y");
    return make_HoldsA16_8();
}

int32_t c_call_HoldsA16(SHoldsA16 (*f)(SHoldsA16, int32_t)) {
    SHoldsA16 r = f(make_HoldsA16_9(), 3);
    CHECK(same_HoldsA16(r, make_HoldsA16_10()), "call HoldsA16 result");
    return 1;
}

int32_t c_call_many_HoldsA16(SHoldsA16 (*f)(int64_t, int64_t, int64_t, int64_t, int64_t, SHoldsA16, double, double, double, double, double, double, double, SHoldsA16, int32_t)) {
    SHoldsA16 r = f(31, 32, 33, 34, 35, make_HoldsA16_3(), 0.5, 1.5, 2.5, 3.5, 4.5, 5.5, 6.5, make_HoldsA16_4(), 36);
    CHECK(same_HoldsA16(r, make_HoldsA16_11()), "call many HoldsA16 result");
    return 1;
}

SHoldsA16 (*c_get_echo_HoldsA16(void))(SHoldsA16, int32_t) { return c_echo_HoldsA16; }

int32_t c_named_HoldsA16(void) {
    SHoldsA16 r = hkl_named_HoldsA16(make_HoldsA16_9(), 3);
    CHECK(same_HoldsA16(r, make_HoldsA16_10()), "named HoldsA16 result");
    return 1;
}
