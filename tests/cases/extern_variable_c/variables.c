// The C side of the test: variables that C defines and hkl reads and changes.
#include <stdint.h>

typedef struct Point {
    int32_t x;
    int32_t y;
    double weight;
} Point;

typedef enum Mode { MODE_OFF = 0, MODE_ON = 1, MODE_AUTO = 7 } Mode;

int32_t counter = 41;
int64_t big_number = -5000000000LL;
uint8_t small = 200;
double ratio = 0.25;
_Bool flag = 1;
const char library_version[] = "3.55.0";
const char *greeting = "hello from C";
Point origin = { 3, 4, 1.5 };
Point corners[2] = { { 1, 2, 0.5 }, { 5, 6, 2.5 } };
Mode mode = MODE_AUTO;
int32_t named_in_c = 9;

static int64_t c_double(int64_t value) {
    return value * 2;
}

int64_t (*doubler)(int64_t) = c_double;

// What C sees of the variables after hkl changed them.
int32_t c_counter(void) {
    return counter;
}

int32_t c_origin_sum(void) {
    return origin.x + origin.y;
}

// C changes a variable while hkl holds its address.
void c_bump(void) {
    counter += 100;
}
