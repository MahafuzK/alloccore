#include "allocator.h"

void *my_malloc(size_t size) {
    Block *current = get_free_list();

    while (current != NULL) {

        if (current->is_free && current->size >= size) {
            current->is_free = 0;
            return (void *)(current + 1);
        }

        current = current->next;
    }

    return NULL;
}

void my_free(void *ptr) {
    if (ptr == NULL) {
        return;
    }

    Block *block = (Block *)ptr - 1;
    block->is_free = 1;
}