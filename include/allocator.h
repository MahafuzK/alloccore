#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

typedef struct Block {
    size_t size;
    int is_free;
    struct Block *next;
} Block;

int heap_init(size_t size);
void heap_destroy(void);
void print_heap_info(void);
void print_free_list(void);
void *my_malloc(size_t size);
Block *get_free_list(void);
void my_free(void *ptr);
void coalesce(void);
void *my_malloc_best_fit(size_t size);
void print_fragmentation_stats(void);

#endif