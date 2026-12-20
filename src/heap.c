#include <stdio.h>
#include <sys/mman.h>
#include "allocator.h"

static void *heap_start = NULL;
static size_t heap_size = 0;

int heap_init(size_t size) {
    heap_start = mmap(NULL, size,PROT_READ | PROT_WRITE,MAP_PRIVATE | MAP_ANON,-1, 0);

    if (heap_start == MAP_FAILED) {
        perror("mmap failed");
        return -1;
    }

    heap_size = size;
    return 0;
}

void heap_destroy(void) {
    if (heap_start != NULL) {
        munmap(heap_start, heap_size);
        heap_start = NULL;
        heap_size = 0;
    }
}