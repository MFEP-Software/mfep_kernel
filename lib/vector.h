#include <stdint.h>
#include <stddef.h>

#include "memory_manager.h"
#include "memcpy.h"

#pragma once

typedef struct {
    void *data;
    size_t element_size;
    int32_t elements;
} vector;

vector vector_create_with_element_size(size_t);
#define vector_create(type) \
    vector_create_with_element_size(sizeof(type))

#define vector_at(vec, index) \
    ((void *)((char *)(vec).data + (size_t)(index) * (vec).element_size))

void vector_set(vector *, int32_t, void *);
void vector_push(vector *, void *);
void vector_grow(vector *, int32_t);
int32_t vector_size(vector );
int32_t vector_indecies(vector);
void vector_insert_string(vector *, char *, int32_t);
