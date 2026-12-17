/* A header with one of every kind of declaration that `hklc bind` maps. */

#ifndef MAPPING_H
#define MAPPING_H

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Typedefs of numbers, and a chain of them. */
typedef unsigned char byte_t;
typedef byte_t octet_t;
typedef uint32_t flags32;

/* A struct whose fields C does not show. */
typedef struct counter counter;

struct point {
    int32_t x;
    int32_t y;
};
typedef struct point point_t;

/* A struct with a field of every kind. */
typedef struct shape {
    signed char name[16];
    signed char tiny;
    unsigned short small;
    long wide;
    long long big;
    float ratio;
    double precise;
    bool visible;
    const char *label;
    void *user;
    struct point corners[4];
    struct {
        uint8_t r, g, b, a;
    } color;
    union {
        int32_t whole;
        float part;
    };
    int (*measure)(const struct shape *self, int scale);
    unsigned int kind : 3, solid : 1;
    unsigned int depth;
    size_t count;
    int type;
    int Format;
} shape;

/* A union. */
union value {
    int64_t i;
    double d;
    void *p;
    unsigned char bytes[8];
};

/* Packed: `pack 1`. */
struct packed_pair {
    signed char tag;
    int32_t value;
} __attribute__((packed));

/* Packed, but nothing moves. */
#pragma pack(push, 4)
struct packed_nothing {
    int32_t a;
    int32_t b;
};
#pragma pack(pop)

/* Packed to 2: every field aligned to 2 at most. */
#pragma pack(push, 2)
struct packed_two {
    signed char tag;
    double value;
    short count;
};
#pragma pack(pop)

/* Aligned to more than its fields need: `align 16`. */
struct __attribute__((aligned(16))) aligned_block {
    float x;
    float y;
};

/* Holds an aligned struct, so it is aligned to 16 too. */
struct holds_block {
    signed char tag;
    struct aligned_block block;
};

/* A union aligned to 16. */
union aligned_value {
    struct aligned_block block;
    int64_t i;
};

/* Packed, with an aligned struct in it: MSVC puts that at 16, GCC and clang at 1. hkl
   has no packed type with such a field, so on Windows it is the plain layout, and
   elsewhere it is kept as bytes. */
#pragma pack(push, 1)
struct packed_block {
    signed char tag;
    struct aligned_block block;
};
#pragma pack(pop)

/* A field of no fixed length at the end. */
struct buffer {
    size_t length;
    unsigned char data[];
};

/* Enums: numbered, with two names for one number, negative, large, without a name. */
enum color { COLOR_RED, COLOR_GREEN = 5, COLOR_BLUE, COLOR_LIME = 5 };
typedef enum { MODE_OFF = 0, MODE_ON = 1, MODE_BROKEN = -1 } mode;
enum { ANON_LIMIT = 64 };
typedef enum big { BIG_ONE = 1, BIG_HIGH = 0x80000000u } big;
enum flags { FLAG_A = 1, FLAG_B = 2, FLAG_C = 4 };

/* C functions as values. */
typedef int (*compare_fn)(const void *a, const void *b);
typedef void (*log_fn)(const char *format, ...);
typedef void callback_fn(int value);

/* Macros. */
#define MAPPING_VERSION 3
#define MAPPING_NAME "mapping"
#define MAPPING_PI 3.14159
#define MAPPING_HALF 0.5f
#define MAPPING_MASK 0xFFu
#define MAPPING_NEGATIVE (-7)
#define MAPPING_LARGEST 0x7FFFFFFFFFFFFFFFLL
#define MAPPING_SHIFTED (1 << 4)
#define MAPPING_COMBINED (FLAG_A | FLAG_C)
#define MAPPING_ESCAPED "tab\there \"quoted\"\n"
#define MAPPING_THIRD (1.0 / 3.0)
#define MAPPING_SQUARE(x) ((x) * (x))
#define MAPPING_NOTHING ((void *)0)
#define MAPPING_TYPE int
/* Numbers as pointers and as C functions: markers that C compares. */
#define MAPPING_INVALID ((void *)(intptr_t)-1)
#define MAPPING_SORTED ((compare_fn)0)
#define MAPPING_REVERSED ((compare_fn)-1)
#define MAPPING_HIGH ((const char *)0x1000)
/* The name of the file it is used in: no constant. */
#define MAPPING_HERE __FILE__

/* Functions. */
counter *counter_new(int start);
void counter_free(counter *c);
int counter_add(counter *c, int amount);
long counter_wide(const counter *c);
bool counter_is_even(const counter *c);
int shape_area(const shape *s);
int sum_ints(int count, ...);
double value_as_double(const union value *v);
void sort_ints(int *values, size_t count, compare_fn compare);
int apply(int (*f)(int), int x);
const char *mapping_name(void);
enum color next_color(enum color c);
mode toggle(mode m);
size_t buffer_length(const struct buffer *b);
int CamelCase(int x);
int MAPPING_Upper(int x);
int move(int x);
void use_callback(callback_fn *f, int value);
/* Text: a pointer to `char` is a `ptr<uint8>`. A plain `char` value has the sign of the
   target (unsigned on Linux for arm64), so the values here say `signed char`. */
int count_char(const char *text, signed char wanted);
size_t total_length(const char *const *texts, size_t count);
int is_marker(compare_fn compare);
double packed_two_sum(const struct packed_two *p);
float holds_block_sum(const struct holds_block *h);
int64_t aligned_value_int(const union aligned_value *v);
size_t packed_block_size(const struct packed_block *p);
/* A parameter with the name of a constant (`ANON_LIMIT` is `anon_limit`) keeps it. */
int clamp_to(int value, int anon_limit);

/* Variables. */
extern int mapping_total;
extern const signed char mapping_version_text[];
extern point_t mapping_origin;
extern compare_fn mapping_compare;
extern const char *mapping_greeting;
extern int type;

/* Structs and unions as values, which hkl passes as C does. A union with a number
   with a fraction in it is left out: hkl keeps a union as whole numbers. */
typedef struct { float x, y; } vec2;
typedef struct { double m[4]; } quad;
union bits { uint32_t word; uint8_t bytes[4]; };
union number { int32_t whole; float part; };
typedef bool (*check_fn)(int value);
point_t point_add(point_t a, point_t b);
vec2 vec2_scale(vec2 v, float by);
quad quad_sum(quad a, quad b);
union bits bits_flip(union bits b);
float number_part(union number n);
bool check_twice(check_fn f, int value);

/* A `va_list`: one as a value is left out, since hkl cannot make one; also behind a
   typedef, and where C passes it as a pointer (x64 Linux). A pointer to one is a
   `ptr<uint8>`, also behind a typedef: C takes NULL there, as FormatMessage of
   Windows does. */
typedef va_list mapping_args;
typedef va_list *mapping_args_ptr;
int args_value(int count, va_list args);
int args_named(int count, mapping_args args);
int args_maybe(int count, va_list *args);
int args_maybe_named(mapping_args *args);
int args_maybe_typedef(mapping_args_ptr args);

/* What hkl cannot declare. */
static inline int helper(int x) { return x + 1; }
extern _Thread_local int mapping_per_thread;
static const int mapping_hidden = 3;

#endif
