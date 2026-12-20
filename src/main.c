#include <stdio.h>
#include "allocator.h"

int main() {
    if (heap_init(1024 * 1024) == 0) {
        printf("Heap initialized successfully!\n");
    }

    heap_destroy();

    printf("Heap destroyed!\n");

    return 0;
}