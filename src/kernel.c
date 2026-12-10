#include "kernel.h"
#include <stdbool.h>
#include "memory_manager.h"
#include "io.h"
#include "vfs.h"

#pragma once

int32_t kernel_init() {

    memory_manager_init();
    io_init();
    puts("Memory manager initialized. \n");
    

    int32_t syscall_number = 0;
    
    register int32_t result asm("r0");
    
    puts("Executing syscall...\n");
    __asm volatile (
        "mov r4, %[number] \n"
        "svc #0            \n"
        : "=r" (result)
        : [number] "r" (syscall_number)
        : "r4", "memory"
    );

    puts("Syscall executed.\n");
    vfs_init();

    return kernel_loop();
}

int32_t kernel_loop() {

    bool should_terminate = false;
    while (!should_terminate) {
        
    }
    kernel_terminate();
}

void kernel_terminate() {

}
