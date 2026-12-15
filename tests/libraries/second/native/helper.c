/* C code of the library `second`: it calls a function of hkl by the name that
   `as "second_offset"` gives it, which is not an export. */

#include <stdint.h>

int64_t second_offset(int64_t value);

int64_t second_helper(int64_t value) {
    return second_offset(value) + 1;
}
