
#include "memory_manager.h"
#include "memory/ram.h"
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "io.h"

typedef struct {
    int32_t block_id;
    size_t size;
    uintptr_t base;
    int32_t pid;
} memory_block;

extern uint32_t _memory_manager_start;
extern uint32_t _memory_manager_end;

extern uint32_t _memory_manager_data_start;
extern uint32_t _memory_manager_data_end;

#define MEMORY_BLOCK_HEADER_SIZE (sizeof(int32_t))
#define MEMORY_ALIGNMENT 8u

#define MAX_HEAP_MEMBERS 512
#define HEAP_SIZE (sizeof(memory_block) * MAX_HEAP_MEMBERS + sizeof(size_t))

memory_block *memory_heap;

static size_t active_allocations = 0;


// Align an address upwards.
// Alignment must be a power of two.
static uintptr_t align_up(uintptr_t address, size_t alignment) {
    return (address + alignment - 1) & ~((uintptr_t)alignment - 1);
}


// Calculate where allocatable RAM begins.
static uintptr_t calculate_memory_base(void) {
    return (uintptr_t)&_memory_manager_data_start;
}


// Initialize the memory manager.
int32_t memory_manager_init(void) {
    ram_init();

    memory_heap = (memory_block *)&_memory_manager_start;

    // Reset all metadata entries.
    for (size_t i = 0; i < MAX_HEAP_MEMBERS; i++) {
        memory_heap[i] = (memory_block){0};
    }

    active_allocations = 0;

    return 0;
}


// Search for a free memory block.
//
// Uses first-fit allocation:
// 1. Find an unused metadata slot.
// 2. Search allocated blocks by their physical address.
// 3. Check gaps between allocations.
// 4. Check remaining RAM.
//
// Returned user pointers are always 8-byte aligned.
memory_block *search_for_free_memory_block(size_t size) {

    if (size == 0) {
        return NULL;
    }

    // Check for size overflow.
    if (size > SIZE_MAX - MEMORY_BLOCK_HEADER_SIZE) {
        return NULL;
    }

    // Include the block ID header.
    size_t total_size = size + MEMORY_BLOCK_HEADER_SIZE;

    // Find an unused metadata slot.
    size_t free_slot = MAX_HEAP_MEMBERS;

    for (size_t i = 0; i < MAX_HEAP_MEMBERS; i++) {
        if (memory_heap[i].pid == 0) {
            free_slot = i;
            break;
        }
    }

    if (free_slot == MAX_HEAP_MEMBERS) {
        return NULL;
    }

    // Get the boundaries of available RAM.
    uintptr_t cursor = calculate_memory_base();
    uintptr_t ram_end = (uintptr_t)ram_base() + ram_size();

    if (cursor > ram_end) {
        return NULL;
    }

    // Declare candidate_base outside the loop because
    // it is needed when creating the allocation metadata.
    uintptr_t candidate_base = 0;

    while (true) {

        // Align the USER pointer, not the header.
        uintptr_t aligned_user = align_up(
            cursor + MEMORY_BLOCK_HEADER_SIZE,
            MEMORY_ALIGNMENT
        );

        candidate_base = aligned_user - MEMORY_BLOCK_HEADER_SIZE;

        // Find the next allocated block.
        size_t next_block = MAX_HEAP_MEMBERS;
        uintptr_t next_base = UINTPTR_MAX;

        for (size_t i = 0; i < MAX_HEAP_MEMBERS; i++) {

            if (memory_heap[i].pid == 0) {
                continue;
            }

            uintptr_t block_base = memory_heap[i].base;

            if (block_base >= cursor && block_base < next_base) {
                next_base = block_base;
                next_block = i;
            }
        }

        // Check whether the candidate fits inside RAM.
        if (candidate_base > ram_end ||
            total_size > ram_end - candidate_base) {
            return NULL;
            }

            // No more allocated blocks.
            // Use the remaining RAM.
            if (next_block == MAX_HEAP_MEMBERS) {
                break;
            }

            // Alignment moved our candidate past the next block.
            // Skip that block and continue searching.
            if (candidate_base > next_base) {

                cursor = next_base
                + MEMORY_BLOCK_HEADER_SIZE
                + memory_heap[next_block].size;

                if (cursor > ram_end) {
                    return NULL;
                }

                continue;
            }

            // Check whether the allocation fits before this block.
            if (total_size <= next_base - candidate_base) {
                break;
            }

            // Not enough space.
            // Continue searching after the existing block.
            cursor = next_base
            + MEMORY_BLOCK_HEADER_SIZE
            + memory_heap[next_block].size;

            if (cursor > ram_end) {
                return NULL;
            }
    }

    // Create the new allocation metadata.
    memory_block block = {0};

    block.block_id = (int32_t)free_slot;
    block.size = size;
    block.base = candidate_base;
    block.pid = 1;

    memory_heap[free_slot] = block;

    return &memory_heap[free_slot];
}


// Allocate memory.
static void *memory_allocate(size_t size, int32_t pid) {

    if (size == 0 || pid == 0) {
        return NULL;
    }

    io_init();

    puts("Starting memory allocation with size: ");
    putint32((int32_t)size);
    puts("\n");

    // Search for a free memory block.
    memory_block *free_block = search_for_free_memory_block(size);

    if (free_block == NULL) {
        puts("Memory allocation failed!\n");
        return NULL;
    }

    // Write the block ID into the header.
    // The header is immediately before the user pointer.
    int32_t *header = (int32_t *)(uintptr_t)free_block->base;
    *header = free_block->block_id;

    free_block->pid = pid;

    puts(", stored PID = ");
    putint32(free_block->pid);

    puts(", block ID = ");
    putint32(free_block->block_id);
    puts("\n");

    // Calculate the actual user-accessible pointer.
    void *user_pointer = (void *)(
        free_block->base + MEMORY_BLOCK_HEADER_SIZE
    );

    active_allocations++;

    puts("Memory block with id ");
    putint32(free_block->block_id);

    puts(" created successfully, starting at address ");
    putint32((int32_t)free_block->base);

    puts(" with size ");
    putint32((int32_t)size);
    puts("b\n");

    return user_pointer;
}


// Kernel allocation.
void *kmalloc(size_t size) {
    return memory_allocate(size, 1);
}


// Process allocation.
void *pmalloc(size_t size, int32_t pid) {
    return memory_allocate(size, pid);
}


// Free previously allocated memory.
void memory_free(void *alloc) {

    if (alloc == NULL) {
        return;
    }

    uintptr_t address = (uintptr_t)alloc;

    uintptr_t heap_start = calculate_memory_base();
    uintptr_t ram_end = (uintptr_t)ram_base() + ram_size();

    // Check whether the pointer is inside the managed memory region.
    if (address < heap_start + MEMORY_BLOCK_HEADER_SIZE ||
        address >= ram_end) {

        puts("Invalid memory pointer!\n");
    return;
        }

        // Read the block ID from the header immediately before the pointer.
        int32_t *header = (int32_t *)(
            address - MEMORY_BLOCK_HEADER_SIZE
        );

        int32_t block_id = *header;

        puts("FREE: Block ID from header = ");
        putint32(block_id);

        puts(", PID in metadata = ");

        if (block_id >= 0 && block_id < MAX_HEAP_MEMBERS) {
            putint32(memory_heap[block_id].pid);
        }

        puts("\n");

        // Validate the block ID.
        if (block_id < 0 || block_id >= MAX_HEAP_MEMBERS) {
            puts("Invalid memory block ID!\n");
            return;
        }

        memory_block *block = &memory_heap[block_id];

        // Check whether this block is actually allocated.
        if (block->pid == 0) {
            puts("Memory block is already free!\n");
            return;
        }

        // Verify that this is the exact pointer returned by memory_allocate().
        uintptr_t expected_address =
        block->base + MEMORY_BLOCK_HEADER_SIZE;

        if (address != expected_address) {
            puts("Invalid memory pointer!\n");
            return;
        }

        puts("Pointer at location ");
        putint32((int32_t)address);
        puts(" freed.\n");

        // Clear the metadata entry.
        *block = (memory_block){0};

        // Decrease the active allocation count.
        if (active_allocations > 0) {
            active_allocations--;
        }
}
