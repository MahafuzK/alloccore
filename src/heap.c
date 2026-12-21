#include <stdio.h>
#include <sys/mman.h>
#include "allocator.h"

static void *heap_start = NULL;
static size_t heap_size = 0;
static Block *free_list = NULL;

int heap_init(size_t size) {

    if (size <= sizeof(Block)) {
        printf("Heap size is too small.\n");
        return -1;
    }

    heap_start = mmap(NULL, size,
                      PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANON,
                      -1, 0);

    if (heap_start == MAP_FAILED) {
        perror("mmap failed");
        heap_start = NULL;
        return -1;
    }

    free_list = (Block *)heap_start;

    free_list->size = size - sizeof(Block);
    free_list->is_free = 1;
    free_list->next = NULL;

    heap_size = size;

    return 0;
}

void heap_destroy(void) {

    if (heap_start != NULL) {
        munmap(heap_start, heap_size);

        heap_start = NULL;
        heap_size = 0;
        free_list = NULL;
    }
}

void print_heap_info(void) {

    if (free_list == NULL) {
        printf("Heap not initialized.\n");
        return;
    }

    printf("Block size: %zu bytes\n", free_list->size);
    printf("Block free: %d\n", free_list->is_free);
    printf("Heap address: %p\n", heap_start);
    printf("Block address: %p\n", (void *)free_list);
}

void print_free_list(void) {

    Block *current = free_list;

    while (current != NULL) {
        printf("Block address: %p\n", (void *)current);
        printf("Block size: %zu\n", current->size);
        printf("Is free: %d\n", current->is_free);

        current = current->next;
    }
}

Block *get_free_list(void) {
    return free_list;
}

void print_fragmentation_stats(void) {

    Block *current = get_free_list();

    if (current == NULL) {
        printf("Heap not initialized.\n");
        return;
    }

    size_t total_free = 0;
    size_t largest_free = 0;
    size_t free_blocks = 0;

    while (current != NULL) {

        if (current->is_free) {
            total_free += current->size;
            free_blocks++;

            if (current->size > largest_free) {
                largest_free = current->size;
            }
        }

        current = current->next;
    }

    double fragmentation = 0.0;

    if (total_free > 0) {
        fragmentation =
            (1.0 - (double)largest_free / total_free) * 100.0;
    }

    printf("\n===== FRAGMENTATION STATISTICS =====\n");
    printf("Total free memory: %zu bytes\n", total_free);
    printf("Largest free block: %zu bytes\n", largest_free);
    printf("Number of free blocks: %zu\n", free_blocks);
    printf("External fragmentation: %.2f%%\n", fragmentation);
}