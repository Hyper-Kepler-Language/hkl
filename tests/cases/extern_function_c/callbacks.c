// The C side of the test: it calls hkl functions through a field of a struct, by
// their name, and hands out the addresses of its own functions.
#include <stdint.h>
#include <stddef.h>

typedef struct Handler {
    uint32_t id;
    uint32_t (*on_message)(uint32_t severity, const char *text, void *user);
    void *user;
} Handler;

// Calls the callback of the handler, the way a library calls what it was given.
uint32_t c_dispatch(const Handler *handler, uint32_t severity, const char *text) {
    if (handler->on_message == NULL) {
        return 0;
    }
    return handler->on_message(severity, text, handler->user) + handler->id;
}

static int64_t c_add(int64_t a, int64_t b) {
    return a + b;
}

static int64_t c_multiply(int64_t a, int64_t b) {
    return a * b;
}

// Like `dlsym` or `GetProcAddress`: a function found by its name, as an address.
void *c_lookup(const char *name) {
    if (name[0] == 'a') {
        return (void *)c_add;
    }
    if (name[0] == 'm') {
        return (void *)c_multiply;
    }
    return NULL;
}

// The same, as a pointer to a function.
typedef int64_t (*binary)(int64_t, int64_t);

binary c_pick(int32_t which) {
    return which == 0 ? c_add : c_multiply;
}

// Small whole numbers, which C widens.
int8_t c_apply_small(int8_t (*step)(int8_t), int8_t value) {
    return (int8_t)(step(value) + 1);
}

// A callback that gives an enum of C, which C keeps as an `int32_t`.
int32_t c_check(int32_t (*check)(int32_t), int32_t value) {
    return check(value);
}

// An hkl function that C calls by its name.
extern int32_t hkl_triple(int32_t value);

int32_t c_call_by_name(int32_t value) {
    return hkl_triple(value) + 1;
}
