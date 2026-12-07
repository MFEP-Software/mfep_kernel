#pragma once

#include "kernel.h"
#include "uart/uart.h"
#include "io.h"

int kernel_main() {

    io_init();
    puts("Initializing kernel. \n");

    kernel_init();
}
