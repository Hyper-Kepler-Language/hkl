/* The functions of mapping.h. */

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

#include "mapping.h"

struct counter {
    int value;
};

int mapping_total = 0;
const signed char mapping_version_text[] = "mapping 1.2";
point_t mapping_origin = { 10, 20 };
compare_fn mapping_compare = 0;
const char *mapping_greeting = "hello";
int type = 4;

counter *counter_new(int start) {
    counter *c = malloc(sizeof(counter));
    c->value = start;
    return c;
}

void counter_free(counter *c) {
    free(c);
}

int counter_add(counter *c, int amount) {
    c->value += amount;
    mapping_total += amount;
    return c->value;
}

long counter_wide(const counter *c) {
    return (long)c->value * 1000;
}

bool counter_is_even(const counter *c) {
    return c->value % 2 == 0;
}

int shape_area(const shape *s) {
    int area = (s->corners[2].x - s->corners[0].x) * (s->corners[2].y - s->corners[0].y);
    if (s->measure) {
        area += s->measure(s, 10);
    }
    return area + s->color.g + s->whole + (int)s->kind + s->type + s->Format + (int)s->depth;
}

int sum_ints(int count, ...) {
    va_list args;
    va_start(args, count);
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += va_arg(args, int);
    }
    va_end(args);
    return total;
}

double value_as_double(const union value *v) {
    return v->d;
}

void sort_ints(int *values, size_t count, compare_fn compare) {
    qsort(values, count, sizeof(int), compare);
}

int apply(int (*f)(int), int x) {
    return f(x);
}

const char *mapping_name(void) {
    return "mapping";
}

enum color next_color(enum color c) {
    return c == COLOR_RED ? COLOR_GREEN : c == COLOR_GREEN ? COLOR_BLUE : COLOR_RED;
}

mode toggle(mode m) {
    return m == MODE_ON ? MODE_OFF : MODE_ON;
}

size_t buffer_length(const struct buffer *b) {
    return b->length;
}

int CamelCase(int x) {
    return x * 2;
}

int MAPPING_Upper(int x) {
    return x * 3;
}

int move(int x) {
    return x + 100;
}

void use_callback(callback_fn *f, int value) {
    f(value);
}

double packed_two_sum(const struct packed_two *p) {
    return p->tag + p->value + p->count;
}

float holds_block_sum(const struct holds_block *h) {
    return h->tag + h->block.x + h->block.y;
}

int64_t aligned_value_int(const union aligned_value *v) {
    return v->i;
}

size_t packed_block_size(const struct packed_block *p) {
    return sizeof(*p) + (size_t)p->tag;
}

point_t point_add(point_t a, point_t b) {
    point_t sum = { a.x + b.x, a.y + b.y };
    return sum;
}

vec2 vec2_scale(vec2 v, float by) {
    vec2 out = { v.x * by, v.y * by };
    return out;
}

quad quad_sum(quad a, quad b) {
    quad out;
    for (int i = 0; i < 4; i++) {
        out.m[i] = a.m[i] + b.m[i];
    }
    return out;
}

union bits bits_flip(union bits b) {
    union bits out;
    out.word = ~b.word;
    return out;
}

float number_part(union number n) {
    return n.part;
}

bool check_twice(check_fn f, int value) {
    return f(value) && f(value + 1);
}

int clamp_to(int value, int anon_limit) {
    return value < anon_limit ? value : anon_limit;
}

int count_char(const char *text, signed char wanted) {
    int count = 0;
    for (; *text; text++) {
        if (*text == wanted) {
            count++;
        }
    }
    return count;
}

size_t total_length(const char *const *texts, size_t count) {
    size_t total = 0;
    for (size_t i = 0; i < count; i++) {
        total += strlen(texts[i]);
    }
    return total;
}

int is_marker(compare_fn compare) {
    if (compare == MAPPING_SORTED) {
        return 1;
    }
    if (compare == MAPPING_REVERSED) {
        return 2;
    }
    return 0;
}

int args_value(int count, va_list args) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += va_arg(args, int);
    }
    return total;
}

int args_named(int count, mapping_args args) {
    return args_value(count, args);
}

/* Without arguments (NULL), the count itself. */
int args_maybe(int count, va_list *args) {
    if (args == NULL) {
        return count;
    }
    return args_value(count, *args);
}

int args_maybe_named(mapping_args *args) {
    return args_maybe(1, args);
}

int args_maybe_typedef(mapping_args_ptr args) {
    return args_maybe(2, args);
}
