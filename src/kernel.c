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
    vector_insert_string(&name, "File 10010", 10);
    int32_t *data = (int32_t*)kmalloc(sizeof(int32_t)*8);
    *data = 100;
    file f = vfs_add_file(vfs_get_root_directory(), name, data, sizeof(int32_t)*8);

    vector *stored_names = (vector *)vfs_get_root_directory()->names.data;
    putvec(*stored_names, *"c");
    puts("\n");
    putint32(*(int32_t *)vfs_get_file_data(f));
    
    return kernel_loop(); // test
}

int32_t kernel_loop() {

    bool should_terminate = false;
    while (!should_terminate) {
        
    }
    kernel_terminate();
}

void kernel_terminate() {

}
