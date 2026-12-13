#include "syscall.h"

int32_t syscall_dispatch(int32_t syscall_message, int32_t arg0) {
    (void)arg0;

    // Keep this as simple branches: Bramble currently mishandles the Thumb
    // PC bit on switch jump-table entries.
    if (syscall_message >= 0 && syscall_message <= 3) {
        return 123;
    }

    return -1;
}
