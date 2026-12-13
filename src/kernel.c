#include "kernel.h"
#include <stdbool.h>
#include "memory_manager.h"
#include "vfs.h"
#include "io.h"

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
    vector name1 = vector_create(char);
    vector_insert_string(&name1, "program1.ELF", 12);
    vector name2 = vector_create(char);
    vector_insert_string(&name2, "directory 100 :)", 16);

    uint32_t id = vfs_add_inode(1, kmalloc(1024), 1024);

    file f1 = vfs_add_file(vfs_get_root_dir(), name1);
    vfs_add_dir(vfs_get_root_dir(), name2);

    vfs_link_file_to_inode(f1, id);

    vfs_print_dir(vfs_get_root_dir());
    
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
