// The C side of the test: enums go to and from hkl as their numbers, and a struct
// with enum fields has the same layout on both sides.
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

typedef enum Result {
    RESULT_SUCCESS = 0,
    RESULT_NOT_READY = 1,
    RESULT_TIMEOUT = 2,
    RESULT_ERROR_OUT_OF_HOST_MEMORY = -1,
    RESULT_ERROR_DEVICE_LOST = -4,
} Result;

typedef struct Image {
    uint8_t kind;       // an enum of hkl with `uint8` numbers
    Result result;      // a C enum: an int
    uint64_t size;
    int16_t shift;      // an enum of hkl with `int16` numbers
    Result last;
    uint64_t flags;     // an enum of hkl with `uint64` numbers
    uint8_t tail;
} Image;

// What C says about the struct, to compare with hkl's `size_of`.
int64_t c_image_size(void) { return (int64_t)sizeof(Image); }
int64_t c_offset(int32_t field) {
    switch (field) {
        case 0: return (int64_t)offsetof(Image, kind);
        case 1: return (int64_t)offsetof(Image, result);
        case 2: return (int64_t)offsetof(Image, size);
        case 3: return (int64_t)offsetof(Image, shift);
        case 4: return (int64_t)offsetof(Image, last);
        case 5: return (int64_t)offsetof(Image, flags);
        default: return (int64_t)offsetof(Image, tail);
    }
}
int64_t c_result_size(void) { return (int64_t)sizeof(Result); }

// By value, as a parameter and as a result.
int32_t c_number(Result r) { return (int32_t)r; }
Result c_worse(Result r) { return r == RESULT_SUCCESS ? RESULT_TIMEOUT : RESULT_ERROR_DEVICE_LOST; }
// A number that is none of the variants, as a newer library might give.
Result c_unknown(void) { return (Result)1000001003; }
uint8_t c_next_kind(uint8_t kind) { return (uint8_t)(kind + 1); }
int16_t c_negate_shift(int16_t shift) { return (int16_t)-shift; }
uint64_t c_flip(uint64_t flags) { return ~flags; }

// After the declared parameters: every value comes as an `int`.
int64_t c_add_all(int32_t count, ...) {
    va_list args;
    va_start(args, count);
    int64_t total = 0;
    for (int32_t i = 0; i < count; i++) {
        total += va_arg(args, int);
    }
    va_end(args);
    return total;
}

// Through a pointer: C fills the fields, then reads them back.
void c_fill(Image* out) {
    out->kind = 200;
    out->result = RESULT_ERROR_OUT_OF_HOST_MEMORY;
    out->size = 4096;
    out->shift = -300;
    out->last = (Result)77;
    out->flags = 0xFFFFFFFFFFFFFFFFull;
    out->tail = 9;
}
int64_t c_sum(const Image* in) {
    return (int64_t)in->kind + (int64_t)in->result + (int64_t)in->size + (int64_t)in->shift
        + (int64_t)in->last + (int64_t)(in->flags == 1 ? 1000 : 0) + (int64_t)in->tail;
}
