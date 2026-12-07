#include <stdint.h>
#include "io.h"

#define RAM_BASE 0x20000000
#define RAM_SIZE (520 * 1024)
#define RAM_END (RAM_BASE + RAM_SIZE)

int32_t ram_init() {
    return 0;
}


int32_t ram_base() {
    return RAM_BASE;
}

int32_t ram_size() {
    return RAM_SIZE;
}

int32_t ram_end() {
    return RAM_END;
}
