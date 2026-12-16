/* The structs of main.hkl as C declares them, and functions that read and change
   them through pointers. */

#include <stddef.h>
#include <stdint.h>

#pragma pack(push, 1)
struct header {
    uint8_t tag;
    uint32_t size;
    uint16_t kind;
    uint32_t pair[2];
};
#pragma pack(pop)

#pragma pack(push, 2)
struct mixed {
    uint8_t a;
    double b;
    uint8_t c;
};
#pragma pack(pop)

struct __attribute__((aligned(16))) lanes {
    float v[4];
};

struct holds_lanes {
    uint8_t first;
    struct lanes lanes;
    uint8_t last;
};

#pragma pack(push, 4)
struct __attribute__((aligned(8))) both {
    uint16_t a;
    uint64_t b;
};
#pragma pack(pop)

/* Read with an aligned load of 16 bytes: it needs the address to be a multiple of 16
   (`movaps` on x64). */
typedef float four __attribute__((vector_size(16)));

/* The size, the alignment and the places of the fields, in the order main.hkl asks. */
int64_t c_layout(int32_t which) {
    switch (which) {
    case 0: return sizeof(struct header);
    case 1: return _Alignof(struct header);
    case 2: return offsetof(struct header, size);
    case 3: return offsetof(struct header, kind);
    case 4: return offsetof(struct header, pair);
    case 5: return sizeof(struct mixed);
    case 6: return _Alignof(struct mixed);
    case 7: return offsetof(struct mixed, b);
    case 8: return offsetof(struct mixed, c);
    case 9: return sizeof(struct lanes);
    case 10: return _Alignof(struct lanes);
    case 11: return sizeof(struct holds_lanes);
    case 12: return _Alignof(struct holds_lanes);
    case 13: return offsetof(struct holds_lanes, lanes);
    case 14: return offsetof(struct holds_lanes, last);
    case 15: return sizeof(struct both);
    case 16: return _Alignof(struct both);
    case 17: return offsetof(struct both, b);
    }
    return -1;
}

uint32_t c_header_grow(struct header *h, uint32_t more) {
    h->size += more;
    h->kind = (uint16_t)(h->kind * 2);
    h->pair[1] = h->pair[0] + 1;
    return h->size;
}

double c_mixed_sum(const struct mixed *m) {
    return m->a + m->b + m->c;
}

float c_lanes_sum(const struct lanes *l) {
    four v = *(const four *)l->v;
    return v[0] + v[1] + v[2] + v[3];
}

float c_holds_sum(const struct holds_lanes *h) {
    return h->first + c_lanes_sum(&h->lanes) + h->last;
}
