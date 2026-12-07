#include "syscall.h"

int32_t syscall_dispatch(int32_t syscall_message, int32_t arg0) {
    switch (syscall_message) {
        case 0: // pmalloc (arg0: size)
            return 123;
        case 1: // memory_free (arg0: ptr)
            return 123;
        case 2: // puts (arg0: ptr, arg1: len)
            return 123;
        case 3: // smth with a filesystem? No idea
            return 123;
        default:
            return -1;
    }
}
