#include "kernel.h"
#include "uart/uart.h"
#include "io.h"

int kernel_main() {

    io_init();
    puts("Initializing kernel. \n");
    return kernel_init();
}
