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

    // file system test
    vector name = vector_create(char);
    char *t = "t";
    vector_push(&name, t);
    vector_push(&name, &"a");
    int32_t *data = (int32_t*)kmalloc(sizeof(int32_t)*8);
    vfs_add_file(vfs_get_root_directory(), name, data, sizeof(int32_t)*8);
    puts("\n");
    putvec(vfs_get_root_directory()->names);
    puts("\n");
    putint32(vfs_get_root_directory()->names.elements);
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
