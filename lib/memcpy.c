#include "memcpy.h"

void memcpy(void *from, void *to, int32_t size) {
    char *ptr_from = from;
    char *ptr_to = to;
    for (int32_t i = 0; i <= size; i++) {
        *ptr_to = *ptr_from;
        ptr_to++;
        ptr_from++;
    }
}
