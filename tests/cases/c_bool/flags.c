/* The C side of main.hkl: C's `bool` as a parameter, a result, a field, and in
   functions that each side calls through a pointer. */

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool on;
    int32_t level;
    bool loud;
} settings;

bool flip(bool value) {
    return !value;
}

bool all_on(const settings *s) {
    return s->on && s->loud;
}

settings toggled(settings s) {
    s.on = !s.on;
    s.loud = !s.loud;
    return s;
}

int32_t count_true(bool (*test)(int32_t), int32_t below) {
    int32_t found = 0;
    for (int32_t i = 0; i < below; i++) {
        if (test(i)) {
            found++;
        }
    }
    return found;
}

static bool is_odd(int32_t value) {
    return (value & 1) != 0;
}

bool (*odd_test(void))(int32_t) {
    return is_odd;
}
