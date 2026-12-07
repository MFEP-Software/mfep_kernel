#include <stdint.h>
#include <memory_manager.h>

#pragma once

typedef struct {
    
} process_context;

typedef struct {
    int32_t pid;
    process_context *context;
} process;
