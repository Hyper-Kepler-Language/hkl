/* A dynamic library written in C, which an hkl program loads with `std::library`:
   a function, and a variable that is found as data. */

#include <stdint.h>

#if defined(_WIN32)
#define EXPORTED __declspec(dllexport)
#else
#define EXPORTED __attribute__((visibility("default")))
#endif

EXPORTED int32_t c_counter = 41;

EXPORTED int32_t c_next(void) {
    c_counter += 1;
    return c_counter;
}
