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
    if (growth <= 0) {
        return;
    }

    int32_t new_elements = vec->elements + growth;
    size_t new_size = new_elements * vec->element_size;

    void *new_data = kmalloc(new_size);
    if (new_data == NULL) {
        return;
    }

    if (vec->data != NULL) {
        memcpy(new_data, vec->data, vec->elements * vec->element_size);
        memory_free(vec->data);
    }

    vec->data = new_data;
    vec->elements = new_elements;
}

void vector_set(vector *vec, int32_t index, void *element) {
    if (index < 0 || index >= vec->elements) {
        return;
    }
    memcpy((char *)vec->data + index * vec->element_size,  
       element,          
       vec->element_size);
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

void vector_insert_string(vector *vec, char *str, int32_t len) {
    if (vec->element_size != sizeof(char)) {
        return;
    }
    for (int i = 0; i < len; i++) {
        vector_push(vec, &str[i]);
    }
}
