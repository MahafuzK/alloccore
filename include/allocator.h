#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

int heap_init(size_t size);
void heap_destroy(void);

#endif