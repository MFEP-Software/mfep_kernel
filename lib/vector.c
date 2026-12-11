#include "vector.h"
#include "io.h"

vector vector_create_with_element_size(size_t size) {
    vector vec = {0};
    vec.data = NULL;
    vec.element_size = size;
    vec.elements = 0;
    return vec;
}
void vector_grow(vector *vec, int32_t growth) {
    if (growth == 0 || vec->elements+growth < 0) {
        return;
    }
    void *new_data = kmalloc(vec->elements*vec->element_size);
    memcpy(vec->data, new_data, vec->elements);

    vec->elements += growth;
    vec->data = new_data;
    memory_free(vec->data);
}

void vector_set(vector *vec, int32_t index, void *element) {
    if (index < 0 || index >= vec->elements) {
        return;
    }
    memcpy(element, (char *)vec->data + (vec->elements-1)*vec->element_size, vec->element_size);
}

void vector_push(vector *vec, void *element) {
    puts("Growing vector!\n");
    vector_grow(vec, 1);
    vector_set(vec, vec->elements-1, element);
}

void vector_insert(vector *vec, int32_t index, void *element) { // inserts it "before" that index, so that the
                                                                // index is the element and shifs everything
                                                                // else back.
    vector_grow(vec, 1);
    memcpy(vec->data + (index*vec->element_size), vec->data + ((index+1)*vec->element_size),
            (vec->elements-index-1)*vec->element_size);
    vector_set(vec, index, element);
}

int32_t vector_size(vector *vec) {
    return vec->elements;
}

int32_t vector_indecies(vector *vec) {
    return vector_size(vec)-1;
}
