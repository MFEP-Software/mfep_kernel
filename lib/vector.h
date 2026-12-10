#include <stdint.h>
#include <stddef.h>

#include "memory_manager.h"

#pragma once

typedef struct {
    void *data;
    size_t element_size;
    int32_t elements;
} vector;

vector vector_create_with_element_size(size_t);
#define vector_create(type) \
    create_vector_with_element((size_t)sizeof(type))

#define vector_at(vector, index) \
    vector->data[index]

void vector_set(vector *, int32_t, void *);
void vector_push(vector *, void *);
void vector_grow(vector *, int32_t);
int32_t vector_size(vector *);
