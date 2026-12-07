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
    int32_t pid; // Will be implemented later on, process ID
} memory_block;

#define MEMORY_BLOCK_HEADER_SIZE (sizeof(int32_t))
#define MAX_HEAP_MEMBERS 512
#define HEAP_SIZE (sizeof(memory_block) * MAX_HEAP_MEMBERS + sizeof(size_t))

memory_block memory_heap[MAX_HEAP_MEMBERS] = {0};
size_t memory_heap_members = 0;


// Calculate where the actual allocatable memory starts.
// The metadata area is reserved at the beginning of RAM.
static uintptr_t calculate_memory_base() {
    return (uintptr_t)ram_base() + HEAP_SIZE;
}


// Initialize the memory manager.
int32_t memory_manager_init() {
    ram_init();

    // Reset all metadata entries.
    for (size_t i = 0; i < MAX_HEAP_MEMBERS; i++) {
        memory_heap[i] = (memory_block){0};
    }

    memory_heap_members = 0;

    return 0;
}


// Search for a free memory block.
//
// Uses first-fit allocation:
// 1. Find an unused metadata slot.
// 2. Search allocated blocks by their physical address.
// 3. Check gaps between allocations.
// 4. Check the remaining memory after the last allocation.
memory_block *search_for_free_memory_block(size_t size) {

    // Check for size overflow.
    if (size > SIZE_MAX - MEMORY_BLOCK_HEADER_SIZE) {
        return NULL;
    }

    // Include the block ID header in the required memory size.
    size_t total_size = size + MEMORY_BLOCK_HEADER_SIZE;


    // Find an unused metadata slot.
    size_t free_slot = MAX_HEAP_MEMBERS;

    for (size_t i = 0; i < MAX_HEAP_MEMBERS; i++) {
        if (memory_heap[i].pid == 0) {
            free_slot = i;
            break;
        }
    }

    // No metadata slots available.
    if (free_slot == MAX_HEAP_MEMBERS) {
        return NULL;
    }


    // Get the boundaries of available RAM.
    uintptr_t cursor = calculate_memory_base();
    uintptr_t ram_end = (uintptr_t)ram_base() + ram_size();

    if (cursor > ram_end) {
        return NULL;
    }


    // Search for a suitable memory gap.
    while (true) {

        size_t next_block = MAX_HEAP_MEMBERS;
        uintptr_t next_base = UINTPTR_MAX;


        // Find the allocated block with the lowest base address
        // that is greater than or equal to our current cursor.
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


        // No more allocated blocks.
        // We can use the remaining memory after the last allocation.
        if (next_block == MAX_HEAP_MEMBERS) {
            break;
        }


        // Check whether there is enough space before the next block.
        if (next_base - cursor >= total_size) {
            break;
        }


        // Not enough space in this gap.
        // Move the cursor past the allocated block.
        cursor = next_base
        + MEMORY_BLOCK_HEADER_SIZE
        + memory_heap[next_block].size;


        // Make sure we haven't exceeded RAM.
        if (cursor > ram_end) {
            return NULL;
        }
    }


    // Check whether the remaining RAM is large enough.
    if (cursor > ram_end || total_size > ram_end - cursor) {
        return NULL;
    }


    // Create the new allocation metadata.
    memory_block block = {0};

    block.block_id = (int32_t)free_slot;
    block.size = size;
    block.base = cursor;
    block.pid = 1;

    memory_heap[free_slot] = block;

    return &memory_heap[free_slot];
}


// Allocate memory.
static void *memory_allocate(size_t size, int32_t pid) {
    io_init();

    puts("Starting memory allocation with size: ");
    putint32((int32_t)size);
    puts("\n");


    // Search for a free memory block.
    memory_block *free_block = search_for_free_memory_block(size);

    // Check whether allocation succeeded.
    if (free_block == NULL) {
        puts("Memory allocation failed!\n");
        return NULL;
    }


    // Write the block ID into the header.
    // The header is located immediately before the user-accessible memory.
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


    // Increase the number of active allocations.
    memory_heap_members++;


    // Original allocation print statements.
    puts("Memory block with id ");
    putint32(free_block->block_id);
    puts(" created successfully, starting at address ");
    putint32((int32_t)free_block->base);
    puts(" with size ");
    putint32((int32_t)size);
    puts("b\n");


    return user_pointer;
}

void *kmalloc(size_t size) {
    return memory_allocate(size, 1); // PID of 1 = Kernel owns the memory
}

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
        address > ram_end) {

        puts("Invalid memory pointer!\n");
    return;
        }


        // Read the block ID from the header immediately before the pointer.
        int32_t *header = (int32_t *)(address - MEMORY_BLOCK_HEADER_SIZE);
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

        // Check whether this block is actually allocated.
        if (memory_heap[block_id].pid == 0) {
            puts("Memory block is already free!\n");
            return;
        }


        // Verify that this is the exact pointer returned by memory_allocate().
        uintptr_t expected_address =
        memory_heap[block_id].base + MEMORY_BLOCK_HEADER_SIZE;

        if (address != expected_address) {
            puts("Invalid memory pointer!\n");
            return;
        }


        // Original free print statements.
        puts("Pointer at location ");
        putint32((int32_t)(uintptr_t)alloc);
        puts(" freed.\n");


        // Clear the metadata entry.
        memory_heap[block_id] = (memory_block){0};


        // Decrease the number of active allocations.
        if (memory_heap_members > 0) {
            memory_heap_members--;
        }
}
