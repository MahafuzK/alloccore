#include <stdio.h>
#include <sys/mman.h>
#include "allocator.h"

static void *heap_start = NULL;
static size_t heap_size = 0;
static Block *free_list = NULL;

int heap_init(size_t size) {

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