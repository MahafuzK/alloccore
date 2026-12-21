#include "allocator.h"
#include <stdio.h>
#define ALIGNMENT 8

size_t align_size(size_t size) {
    return (size + ALIGNMENT - 1) & ~(ALIGNMENT - 1);
}

// First Fit Allocation
void *my_malloc(size_t size) {

    if (size == 0) {
        return NULL;
    }

    size = align_size(size);

    Block *current = get_free_list();

    while (current != NULL) {

        if (current->is_free && current->size >= size) {

            // Split the block if enough space is available
            if (current->size >= size + sizeof(Block) + ALIGNMENT) {

                Block *new_block =
                    (Block *)((char *)(current + 1) + size);

                new_block->size =
                    current->size - size - sizeof(Block);

                new_block->is_free = 1;
                new_block->next = current->next;

                current->size = size;
                current->next = new_block;
            }

            current->is_free = 0;

            return (void *)(current + 1);
        }

        current = current->next;
    }

    return NULL;
}

// Best Fit Allocation
void *my_malloc_best_fit(size_t size) {

    if (size == 0) {
        return NULL;
    }

    size = align_size(size);

    Block *current = get_free_list();
    Block *best = NULL;

    // Find the smallest suitable free block
    while (current != NULL) {

        if (current->is_free && current->size >= size) {

            if (best == NULL || current->size < best->size) {
                best = current;
            }
        }

        current = current->next;
    }

    // No suitable block found
    if (best == NULL) {
        return NULL;
    }

    // Split the selected block if possible
    if (best->size >= size + sizeof(Block) + ALIGNMENT) {

        Block *new_block =
            (Block *)((char *)(best + 1) + size);

        new_block->size =
            best->size - size - sizeof(Block);

        new_block->is_free = 1;
        new_block->next = best->next;

        best->size = size;
        best->next = new_block;
    }

    best->is_free = 0;

    return (void *)(best + 1);
}

// Free Memory
void my_free(void *ptr) {

    if (ptr == NULL) {
        return;
    }

    Block *current = get_free_list();

    while (current != NULL) {

        void *block_address = (void *)(current + 1);

        if (block_address == ptr) {

            // Prevent double free
            if (current->is_free) {
                return;
            }

            current->is_free = 1;

            coalesce();

            return;
        }

        current = current->next;
    }

    // Pointer does not belong to our allocator
    printf("Invalid pointer passed to my_free().\n");
}

// Merge Adjacent Free Blocks
void coalesce(void) {

    Block *current = get_free_list();

    while (current != NULL && current->next != NULL) {

        if (current->is_free && current->next->is_free) {

            current->size +=
                sizeof(Block) + current->next->size;

            current->next = current->next->next;

        } else {
            current = current->next;
        }
    }
}