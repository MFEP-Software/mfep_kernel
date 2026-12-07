#include <stdint.h>
#include <stddef.h>

int32_t memory_manager_init();
void *kmalloc(size_t);
void *pmalloc(size_t, int32_t);
void memory_free(void*);

